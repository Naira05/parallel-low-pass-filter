#pragma once

#include <cstdint>
#include <string>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

struct Image {
    int width = 0;
    int height = 0;
    int channels = 0;    
    std::vector<uint8_t> pixels;  // row by row, top row first, channels values per pixel
};

inline int pixelIndex(const Image& image, int row, int col, int channel) {
    return (row * image.width + col) * image.channels + channel;
}

inline Image readImage(const std::string& path) {
    Image image;
    int channelsInFile;
    stbi_info(path.c_str(), &image.width, &image.height, &channelsInFile);

    // drop the alpha channel for blurring with 0 padding
    bool hasAlpha = (channelsInFile == 2 || channelsInFile == 4);
    image.channels = hasAlpha ? channelsInFile - 1 : channelsInFile;

    uint8_t* loadedPixels = stbi_load(path.c_str(), &image.width, &image.height, &channelsInFile, image.channels);
    image.pixels.assign(loadedPixels, loadedPixels + image.width * image.height * image.channels);
    stbi_image_free(loadedPixels);
    return image;
}

inline void writeImage(const std::string& path, const Image& image) {
    int bytesPerRow = image.width * image.channels;
    stbi_write_png(path.c_str(), image.width, image.height, image.channels, image.pixels.data(), bytesPerRow);
}
