#include "common/command_runner.h"
#include "common/csv_writer.h"

#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

double calculateMedian(double values[], int count) {
    sort(values, values + count);
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2.0;
}

void runAndAppendMedian(
    const benchmark::Options& options,
    const string& csvPath,
    int runCount,
    int& configurationsLeft) {
    double times[10];
    benchmark::Result result;

    for (int i = 0; i < runCount; i++) {
        result = benchmark::run(options);
        times[i] = result.elapsedMilliseconds;
    }

    result.elapsedMilliseconds = calculateMedian(times, runCount);
    benchmark::appendCsv(result, csvPath);
    cout << --configurationsLeft << " configurations left" << endl;
}

int main() {
    const int runCount = 10;
    const int kernelSizes[] = {3, 27, 49};
    const int workerCounts[] = {4, 8, 16};
    const string schedules[] = {"static", "dynamic", "dynamic", "guided"};
    const int chunks[] = {0, 2, 16, 0};
    const string images[] = {
        "bird_1024.png",
        "bird_2048.png",
        "bird_512.png",
        "flower_1024.png",
        "flower_2048.png",
        "flower_512.png",
        "landscape_1024.png",
        "landscape_2048.png",
        "landscape_512.png",
        "lena_1024.png",
        "lena_2048.png",
        "lena_512.png"
    };

    const string root = benchmark::projectRootPath();
    const string sequentialReport = benchmark::joinPath(root, "report\\sequential.csv");
    const string openmpReport = benchmark::joinPath(root, "report\\openmp.csv");
    const string mpiReport = benchmark::joinPath(root, "report\\mpi.csv");
    int configurationsLeft = 576;

    benchmark::build(benchmark::Program::Sequential);
    benchmark::build(benchmark::Program::OpenMP);
    benchmark::build(benchmark::Program::MPI);

    for (int i = 0; i < 12; i++) {
        benchmark::Options options;
        options.inputImage = benchmark::joinPath("data\\input", images[i]);
        options.outputImage = "data\\output\\benchmark_output.png";

        for (int j = 0; j < 3; j++) {
            options.kernelSize = kernelSizes[j];

            options.program = benchmark::Program::Sequential;
            runAndAppendMedian(options, sequentialReport, runCount, configurationsLeft);

            options.program = benchmark::Program::OpenMP;
            for (int k = 0; k < 3; k++) {
                options.threads = workerCounts[k];
                for (int l = 0; l < 4; l++) {
                    options.schedule = schedules[l];
                    options.chunk = chunks[l];
                    runAndAppendMedian(options, openmpReport, runCount, configurationsLeft);
                }
            }

            options.program = benchmark::Program::MPI;
            for (int k = 0; k < 3; k++) {
                options.ranks = workerCounts[k];
                runAndAppendMedian(options, mpiReport, runCount, configurationsLeft);
            }
        }
    }

    return 0;
}
