#pragma once

#include "modules/image/FormatHandler.hpp"

#include <cstdint>
#include <memory>

namespace love
{
    class TileImage
    {
      public:
        TileImage() = delete;

        // Validate texture size is within [8, 1024]
        static bool validate(int width, int height);
        // Return the next power-of-two texture size
        static size_t getNextTextureSize(int x);

        static void tile(FormatHandler::DecodedImage& image);
        static void tile(FormatHandler::DecodedImage& image, void (*freeSource)(void*));
        static std::unique_ptr<uint8_t[]> untile(const FormatHandler::DecodedImage& image);

        /*
         * Copy a tiled image to another (linearly allocated and aligned) tile buffer
         * @param destination - Destination buffer
         * @param buffer - Source buffer
         * @param width - Non power-of-two width
         * @param height - Non power-of-two height
         * @param bpp - Bytes per pixel
         */
        static void copy(void* destination, const void* buffer, int width, int height, int bpp);

        template<typename T = uint32_t>
        static T* getColor(const void* data, unsigned width, unsigned x, unsigned y)
        {
            return ((T*)data) + TileImage::indexOfTile(width, x, y);
        }

      private:
        // clang-format off
        static constexpr uint32_t COORDINATES[0x40] = {
            0,  1,  4,  5,  16, 17, 20, 21, 2,  3,  6,  7,  18,
            19, 22, 23, 8,  9,  12, 13, 24, 25, 28, 29, 10, 11,
            14, 15, 26, 27, 30, 31, 32, 33, 36, 37, 48, 49, 52,
            53, 34, 35, 38, 39, 50, 51, 54, 55, 40, 41, 44, 45,
            56, 57, 60, 61, 42, 43, 46, 47, 58, 59, 62, 63
        };
        // clang-format on

        static unsigned indexOfTile(const unsigned width, const unsigned x, const unsigned y);

        static void deletePixelBuffer(void* memory);
    };
} // namespace love
