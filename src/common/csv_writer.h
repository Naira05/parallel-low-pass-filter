#pragma once

#include "command_runner.h"

#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <string>

namespace benchmark {

inline std::string escapeCsvField(const std::string& value) {
    if (value.find_first_of(",\"\r\n") == std::string::npos) {
        return value;
    }

    std::string escaped = "\"";
    for (std::string::size_type i = 0; i < value.size(); ++i) {
        if (value[i] == '"') escaped += '"';
        escaped += value[i];
    }
    escaped += '"';
    return escaped;
}

inline void appendCsv(const Result& result, const std::string& csvPath) {
    std::ifstream existingFile(csvPath.c_str(), std::ios::binary);
    const bool writeHeader = !existingFile || existingFile.peek() == std::ifstream::traits_type::eof();

    std::ofstream file(csvPath.c_str(), std::ios::out | std::ios::app);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open CSV file: " + csvPath);
    }

    if (writeHeader) {
        file << "Program,Image,Kernel,Threads,Schedule,Chunk,Time_ms\n";
    }

    file << escapeCsvField(result.program) << ","
         << escapeCsvField(result.image) << ","
         << result.kernelSize << ","
         << result.threads << ","
         << escapeCsvField(result.schedule) << ",";
    if (result.chunk >= 0) {
        file << result.chunk;
    }
    file << "," << std::fixed << std::setprecision(3)
         << result.elapsedMilliseconds << "\n";

    if (!file) {
        throw std::runtime_error("Failed while writing CSV file: " + csvPath);
    }
}

} // namespace benchmark
