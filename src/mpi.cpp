#include <mpi.h>
#include <algorithm>
#include <iostream>
#include <string>
#include "common/image.h"

using namespace std;

// rows [start, end) owned by a rank; base + remainder split so any size works
static void rowRange(int rank, int size, int height, int& start, int& end) {
    int base = height / size;
    int rem = height % size;
    start = rank * base + min(rank, rem);
    end = start + base + (rank < rem ? 1 : 0);
}

// mean filter across all ranks. input/output are the full image on rank 0 only;
void MpiLowPassFilter(const Image& input, Image& output, int kernelSize) {
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // share image metadata with all ranks
    int meta[4] = {input.width, input.height, input.channels, kernelSize};
    MPI_Bcast(meta, 4, MPI_INT, 0, MPI_COMM_WORLD);
    int width = meta[0], height = meta[1], channels = meta[2];
    kernelSize = meta[3];
    int radius = kernelSize / 2;
    int rowBytes = width * channels;

    int start, end;
    rowRange(rank, size, height, start, end);
    int count = end - start;

    // halo: rows this rank must read beyond the ones it owns
    int sendStart = (count > 0) ? max(0, start - radius) : 0;
    int sendEnd = (count > 0) ? min(height, end + radius) : 0;
    int subRows = sendEnd - sendStart;

    // rank 0 sends every other rank its band (owned rows + halo)
    Image sub;
    sub.width = width;
    sub.height = subRows;
    sub.channels = channels;
    sub.pixels.assign(subRows * rowBytes, 0);
    if (rank == 0) {
        for (int r = 1; r < size; r++) {
            int s, e;
            rowRange(r, size, height, s, e);
            if (e == s) continue; // idle rank, owns nothing
            int ss = max(0, s - radius);
            int se = min(height, e + radius);
            MPI_Send(input.pixels.data() + ss * rowBytes, (se - ss) * rowBytes,
                     MPI_UNSIGNED_CHAR, r, 0, MPI_COMM_WORLD);
        }
        // rank 0 keeps its own band
        copy(input.pixels.begin() + sendStart * rowBytes,
             input.pixels.begin() + sendEnd * rowBytes, sub.pixels.begin());
    } else if (count > 0) {
        MPI_Recv(sub.pixels.data(), subRows * rowBytes, MPI_UNSIGNED_CHAR,
                 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    // filter owned rows only; neighbours come from the band, 0 padding outside the image
    Image owned;
    owned.width = width;
    owned.height = count;
    owned.channels = channels;
    owned.pixels.assign(count * rowBytes, 0);
    int area = kernelSize * kernelSize;
    for (int grow = start; grow < end; grow++) {
        for (int col = 0; col < width; col++) {
            for (int ch = 0; ch < channels; ch++) {
                int sum = 0;
                for (int i = -radius; i <= radius; i++) {
                    int nRow = grow + i;
                    if (nRow < 0 || nRow >= height) continue; // 0 padding
                    int lRow = nRow - sendStart; // global -> band-local row
                    for (int j = -radius; j <= radius; j++) {
                        int nCol = col + j;
                        if (nCol < 0 || nCol >= width) continue; // 0 padding
                        sum += sub.pixels[pixelIndex(sub, lRow, nCol, ch)];
                    }
                }
                owned.pixels[pixelIndex(owned, grow - start, col, ch)] = uint8_t((sum + area / 2) / area);
            }
        }
    }

    // gather owned rows back at rank 0 in row order
    vector<int> recvCounts, displs;
    if (rank == 0) {
        recvCounts.resize(size);
        displs.resize(size);
        for (int r = 0; r < size; r++) {
            int s, e;
            rowRange(r, size, height, s, e);
            recvCounts[r] = (e - s) * rowBytes;
            displs[r] = s * rowBytes;
        }
    }
    MPI_Gatherv(owned.pixels.data(), count * rowBytes, MPI_UNSIGNED_CHAR,
                rank == 0 ? output.pixels.data() : nullptr,
                recvCounts.data(), displs.data(), MPI_UNSIGNED_CHAR,
                0, MPI_COMM_WORLD);
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int kernelSize = 3;
    string outputPath = "data/output/lena_mpi.png";
    Image input;
    if (rank == 0) {
        string inputPath = (argc > 1) ? argv[1] : "data/input/lena.png";
        outputPath = (argc > 2) ? argv[2] : outputPath;
        kernelSize = (argc > 3) ? stoi(argv[3]) : 3;

        // an even kernel has no centre pixel
        if (kernelSize % 2 == 0) {
            cout << "kernel size must be odd!!!\n";
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        input = readImage(inputPath);
    }

    Image output = input;

    double t0 = 0.0;
    if (rank == 0) t0 = MPI_Wtime();
    MpiLowPassFilter(input, output, kernelSize);
    double t1 = 0.0;
    if (rank == 0) t1 = MPI_Wtime();

    if (rank == 0) {
        writeImage(outputPath, output);
        cout << "image:  " << output.width << " x " << output.height << "\n";
        cout << "ranks:  " << size << "\n";
        cout << "kernel: " << kernelSize << " x " << kernelSize << "\n";
        cout << "time:   " << (t1 - t0) * 1000 << " ms\n";
    }

    MPI_Finalize();
    return 0;
}
