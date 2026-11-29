#include "image.h"

// mean filter: each output pixel is the average of the kernelSize x kernelSize pixels around it.
// 0 padding is used
void SequentiallowPassFilter(const Image& input, Image& output, int kernelSize) {
    int radius = kernelSize / 2;
    int area = kernelSize * kernelSize;

    for (int row = 0; row < input.height; row++) {
        for (int col = 0; col < input.width; col++) {
            for (int channel = 0; channel < input.channels; channel++) {
                int sum = 0;
                for (int i = -radius; i <= radius; i++) {
                    int nRow = row + i;
                    if (nRow < 0 || nRow >= input.height) continue; // 0 padding
                    for (int j = -radius; j <= radius; j++) {
                        int nCol = col + j;
                        if (nCol < 0 || nCol >= input.width) continue; // 0 padding
                        sum += input.pixels[pixelIndex(input, nRow, nCol, channel)];
                    }
                }
                output.pixels[pixelIndex(output, row, col, channel)] = uint8_t((sum + area / 2) / area); // round to nearest whole number
            }
        }
    }
}
