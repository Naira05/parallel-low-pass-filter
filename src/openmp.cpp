
#include <iostream>
#include <string>
#include "common/image.h"
#include <omp.h>
#include <omp_llvm.h>
using namespace std;

// mean filter: each output pixel is the average of the kernelSize x kernelSize pixels around it.
// 0 padding is used
void OpenMPLowPassFilter(const Image& input, Image& output, int kernelSize) {
    int radius = kernelSize / 2;
    int area = kernelSize * kernelSize;
    const int height = input.height;
    const int width = input.width;

    #pragma omp parallel for collapse(2)  schedule(runtime)

    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {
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

int main(int argc, char* argv[]) {
    string inputPath = argv[1];
    string outputPath = argv[2];
    int kernelSize = (argc > 3) ? stoi(argv[3]) : 3;

    int numThreads = (argc > 4) ? stoi(argv[4]) : 4;
    omp_set_num_threads(numThreads);

    string scheduleMethod = (argc > 5) ? argv[5] : "static";
    int chunk = (argc > 6) ? stoi(argv[6]) : 0;

    // set the openmp scheduling method based on user input
    omp_sched_t scheduleType;
    if (scheduleMethod == "static") {
        scheduleType = omp_sched_static;
    } else if (scheduleMethod == "dynamic") {
        scheduleType = omp_sched_dynamic;
    } else if (scheduleMethod == "guided") {
        scheduleType = omp_sched_guided;
    } else {
        cout << "invalid schedule method, using default static scheduling!\n";
        scheduleType = omp_sched_static;
    }
    omp_set_schedule(scheduleType, chunk);


    // an even kernel has no centre pixel
    if (kernelSize % 2 == 0) {
        cout << "kernel size must be odd!!!\n";
        return 1;
    }

    Image inputImage = readImage(inputPath);
    Image outputImage = inputImage;

   
    double start_time = omp_get_wtime(); 
    OpenMPLowPassFilter(inputImage, outputImage, kernelSize);
    double end_time = omp_get_wtime(); 

    writeImage(outputPath, outputImage);

    double elapsedMilliseconds = (end_time - start_time) * 1000;
    cout << "image:  " << inputImage.width << " x " << inputImage.height << "\n";
    cout << "kernel: " << kernelSize << " x " << kernelSize << "\n";
    cout << "time:   " << elapsedMilliseconds << " ms\n";
    return 0;
}
