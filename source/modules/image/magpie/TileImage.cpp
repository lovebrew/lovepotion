#include "common/Exception.hpp"
#include "common/math.hpp"

#include "modules/image/magpie/TileImage.hpp"

#include <algorithm>
#include <bit>
#include <cstring>
#include <memory>

namespace love
{
    unsigned TileImage::indexOfTile(const unsigned int width, const unsigned int x, const unsigned int y)
    {
        const auto tile_x = x / 8;
        const auto tile_y = y / 8;

        const auto subtile_x = x % 8;
        const auto subtile_y = y % 8;

        return ((width / 8u) * tile_y + tile_x) * 64u + COORDINATES[subtile_y * 8u + subtile_x];
    }

    size_t TileImage::getNextTextureSize(int x)
    {
        auto size = std::clamp<size_t>(x, LOVE_TEX3DS_MIN, LOVE_TEX3DS_MAX);
        return std::bit_ceil(size);
    }

    bool TileImage::validate(int width, int height)
    {
        auto [lo, hi] = std::minmax(width, height);
        return (hi > (int)LOVE_TEX3DS_MAX || lo < (int)LOVE_TEX3DS_MIN);
    }

    void TileImage::deletePixelBuffer(void* memory)
    {
        delete[] (uint8_t*)memory;
    }

    void TileImage::tile(FormatHandler::DecodedImage& image)
    {
        tile(image, TileImage::deletePixelBuffer);
    }

    void TileImage::tile(FormatHandler::DecodedImage& image, void (*freeSource)(void*))
    {
        const auto width  = image.width;
        const auto height = image.height;
        std::unique_ptr<uint8_t, void (*)(void*)> sourceData(image.data, freeSource);

        if (!TileImage::validate(width, height))
            throw love::Exception("Texture dimensions not within [8, 1024]");

        // swap color channels
        size_t imageSize = image.size / 4;
        for (size_t i = 0; i < imageSize; i++)
        {
            unsigned char* p = image.data + 4 * i;
            unsigned char r = p[0], g = p[1], b = p[2], a = p[3];
            p[0] = a;
            p[1] = b;
            p[2] = g;
            p[3] = r;
        }

        // tile
        const auto tiledSize = love::getPixelFormatSliceSize(image.format, width, height);
        uint8_t* data        = nullptr;

        try
        {
            data = new uint8_t[tiledSize] {};
        }
        catch (std::bad_alloc&)
        {
            throw love::Exception(E_OUT_OF_MEMORY);
        }

        auto widthPo2 = TileImage::getNextTextureSize(width);

        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                const auto* source = (const uint32_t*)sourceData.get() + y * width + x;
                *TileImage::getColor<uint32_t>(data, widthPo2, x, y) = *source;
            }
        }

        image.data = data;
    }

    std::unique_ptr<uint8_t[]> TileImage::untile(const FormatHandler::DecodedImage& image)
    {
        auto width  = image.width;
        auto height = image.height;

        const auto widthPo2 = TileImage::getNextTextureSize(width);
        auto data           = std::make_unique<uint8_t[]>(image.size);

        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                const auto* tiled = TileImage::getColor<uint32_t>(image.data, widthPo2, x, y);
                auto* pixel       = data.get() + (y * width + x) * 4;
                std::memcpy(pixel, tiled, 4);
            }
        }

        return data;
    }

    void TileImage::copy(void* destination, const void* buffer, int width, int height, int bpp)
    {
        if (width % 8 != 0 || height % 8 != 0)
            throw love::Exception("Copying tiled data only supports sizes that are multiples of 8.");

        const auto nextWidth = TileImage::getNextTextureSize(width);
        const auto* source   = (const uint8_t*)buffer;
        auto* dest           = (uint8_t*)destination;

        if (width == (int)nextWidth)
            std::memcpy(dest, source, (size_t)width * height * bpp);
        else
        {
            const auto srcRow = width * 8 * bpp;
            const auto dstRow = nextWidth * 8 * bpp;

            for (int row = 0; row < height; row += 8)
            {
                std::memcpy(dest, source, srcRow);
                source += srcRow;
                dest += dstRow;
            }
        }
    }
} // namespace love
