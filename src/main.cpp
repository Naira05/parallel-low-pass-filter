#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <ctime>
#include <iostream>
#include "image.h"

using namespace std;

void SequentiallowPassFilter(const Image& input, Image& output, int kernelSize); // from src/sequential.cpp

int main() {
    Image input = readImage("data/input/lena.png");
    Image output = input;

    cout << "testing sequential...\n";
    clock_t start = clock();
    SequentiallowPassFilter(input, output, 3);
    clock_t end = clock();

    writeImage("data/output/lena_seq.png", output);

    cout << "image: " << input.width << " x " << input.height << "\n";
    cout << "time: " << double(end - start) / CLOCKS_PER_SEC * 1000 << " ms\n";
    return 0;
}
