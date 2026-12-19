#pragma once

#include <array>
#include <cerrno>
#include <cctype>
#include <cstdio>
#include <direct.h>
#include <io.h>
#include <sstream>
#include <stdexcept>
#include <string>

namespace benchmark {

enum class Program {
    Sequential,
    OpenMP,
    MPI
};

struct Options {
    Program program;
    std::string inputImage;
    std::string outputImage;
    int kernelSize;
    int threads;
    std::string schedule;
    int chunk;
    int ranks;

    Options()
        : program(Program::Sequential),
          kernelSize(3),
          threads(4),
          schedule("static"),
          chunk(0),
          ranks(4) {}
};

struct Result {
    std::string program;
    std::string image;
    int kernelSize;
    int threads;
    std::string schedule;
    int chunk;
    double elapsedMilliseconds;
    std::string output;
};

struct ProcessOutput {
    int exitCode;
    std::string text;
};

inline std::string joinPath(const std::string& left, const std::string& right) {
    if (left.empty()) return right;
    if (right.empty()) return left;
    const char last = left[left.size() - 1];
    if (last == '\\' || last == '/') return left + right;
    return left + "\\" + right;
}

inline bool fileExists(const std::string& path) {
    return _access(path.c_str(), 0) == 0;
}

inline std::string projectRootPath() {
    char currentDirectory[4096];
    if (_getcwd(currentDirectory, sizeof(currentDirectory)) == nullptr) {
        throw std::runtime_error("Could not determine the current directory.");
    }

    const std::string current(currentDirectory);
    const std::string sourceFromRoot = joinPath(joinPath(current, "src"), "sequential.cpp");
    if (fileExists(sourceFromRoot)) return current;

    const std::string sourceFromSrc = joinPath(current, "sequential.cpp");
    if (fileExists(sourceFromSrc)) {
        const std::string::size_type separator = current.find_last_of("\\/");
        if (separator != std::string::npos) {
            return current.substr(0, separator);
        }
    }

    throw std::runtime_error("Run the benchmark from the project root or its src directory.");
}

inline bool isAbsolutePath(const std::string& path) {
    return path.size() >= 3 &&
        std::isalpha(static_cast<unsigned char>(path[0])) &&
        path[1] == ':' &&
        (path[2] == '\\' || path[2] == '/');
}

inline std::string resolveProjectPath(const std::string& path) {
    if (path.empty()) {
        throw std::invalid_argument("Image paths must not be empty.");
    }

    std::string normalized(path);
    for (std::string::size_type i = 0; i < normalized.size(); ++i) {
        if (normalized[i] == '/') normalized[i] = '\\';
    }
    if (isAbsolutePath(normalized)) return normalized;
    return joinPath(projectRootPath(), normalized);
}

inline std::string quoteArgument(const std::string& value) {
    if (value.find_first_of("\"%!\r\n") != std::string::npos) {
        throw std::invalid_argument("A command argument contains a character unsafe for the Windows command shell.");
    }
    return "\"" + value + "\"";
}

inline ProcessOutput executeCommand(const std::string& command) {
    const std::string redirectedCommand = command + " 2>&1";
    FILE* pipe = _popen(redirectedCommand.c_str(), "r");
    if (pipe == nullptr) {
        throw std::runtime_error("Failed to start command: " + command);
    }

    std::array<char, 512> buffer;
    std::string output;
    while (std::fgets(buffer.data(), static_cast<int>(buffer.size()), pipe) != nullptr) {
        output += buffer.data();
    }

    const int exitCode = _pclose(pipe);
    ProcessOutput result = {exitCode, output};
    return result;
}

inline std::string programName(Program program) {
    switch (program) {
    case Program::Sequential: return "Sequential";
    case Program::OpenMP: return "OpenMP";
    case Program::MPI: return "MPI";
    }
    throw std::invalid_argument("Unknown benchmark program.");
}

inline double readElapsedMilliseconds(const std::string& output) {
    const std::string::size_type timePosition = output.find("time:");
    if (timePosition == std::string::npos) {
        throw std::runtime_error("The program output did not contain a time measurement:\n" + output);
    }

    std::istringstream timeLine(output.substr(timePosition + 5));
    double elapsedMilliseconds = 0.0;
    std::string unit;
    if (!(timeLine >> elapsedMilliseconds >> unit) || unit != "ms") {
        throw std::runtime_error("Could not parse the program's time measurement:\n" + output);
    }
    return elapsedMilliseconds;
}

inline std::string imageFilename(const std::string& path) {
    const std::string::size_type separator = path.find_last_of("\\/");
    return separator == std::string::npos ? path : path.substr(separator + 1);
}

inline std::string sourceName(Program program) {
    switch (program) {
    case Program::Sequential: return "sequential.cpp";
    case Program::OpenMP: return "openmp.cpp";
    case Program::MPI: return "mpi.cpp";
    }
    throw std::invalid_argument("Unknown benchmark program.");
}

inline std::string targetName(Program program) {
    switch (program) {
    case Program::Sequential: return "benchmark_sequential";
    case Program::OpenMP: return "benchmark_openmp";
    case Program::MPI: return "benchmark_mpi";
    }
    throw std::invalid_argument("Unknown benchmark program.");
}

inline std::string executablePath(Program program) {
    return joinPath(joinPath(projectRootPath(), "build"), targetName(program) + ".exe");
}

inline void build(Program program) {
    const std::string root = projectRootPath();
    const std::string buildDirectory = joinPath(root, "build");
    if (!fileExists(buildDirectory) && _mkdir(buildDirectory.c_str()) != 0 && errno != EEXIST) {
        throw std::runtime_error("Could not create build directory: " + buildDirectory);
    }

    const std::string executable = joinPath(buildDirectory, targetName(program) + ".exe");
    const std::string objectFile = joinPath(buildDirectory, targetName(program) + ".obj");
    const std::string sourceFile = joinPath(joinPath(root, "src"), sourceName(program));

    std::ostringstream buildCommand;
    buildCommand << "cl /nologo /EHsc /O2 /Fo" << quoteArgument(objectFile)
                 << " /Fe" << quoteArgument(executable);

    if (program == Program::OpenMP) {
        buildCommand << " /openmp:llvm";
    } else if (program == Program::MPI) {
        const std::string mpiInclude =
            "C:\\Program Files (x86)\\Microsoft SDKs\\MPI\\Include";
        const std::string mpiLibrary =
            "C:\\Program Files (x86)\\Microsoft SDKs\\MPI\\Lib\\x64";
        if (!fileExists(joinPath(mpiInclude, "mpi.h")) ||
            !fileExists(joinPath(mpiLibrary, "msmpi.lib"))) {
            throw std::runtime_error("Microsoft MPI headers or libraries were not found.");
        }
        buildCommand << " /I" << quoteArgument(mpiInclude);
    }
    buildCommand << " " << quoteArgument(sourceFile);
    if (program == Program::MPI) {
        buildCommand << " /link /LIBPATH:"
                     << quoteArgument("C:\\Program Files (x86)\\Microsoft SDKs\\MPI\\Lib\\x64")
                     << " msmpi.lib";
    }

    const ProcessOutput buildOutput = executeCommand(buildCommand.str());
    if (buildOutput.exitCode != 0) {
        throw std::runtime_error("Build failed for " + programName(program) +
                                 ":\n" + buildOutput.text);
    }
}

inline Result run(const Options& options) {
    if (options.kernelSize <= 0 || options.kernelSize % 2 == 0) {
        throw std::invalid_argument("Kernel size must be a positive odd integer.");
    }
    if (options.program == Program::OpenMP) {
        if (options.threads < 1) {
            throw std::invalid_argument("OpenMP thread count must be at least 1.");
        }
        if (options.schedule != "static" &&
            options.schedule != "dynamic" &&
            options.schedule != "guided") {
            throw std::invalid_argument("OpenMP schedule must be static, dynamic, or guided.");
        }
        if (options.chunk < 0) {
            throw std::invalid_argument("OpenMP chunk size must not be negative.");
        }
    }
    if (options.program == Program::MPI && options.ranks < 1) {
        throw std::invalid_argument("MPI rank count must be at least 1.");
    }

    const std::string inputImage = resolveProjectPath(options.inputImage);
    const std::string outputImage = resolveProjectPath(options.outputImage);
    if (!fileExists(inputImage)) {
        throw std::runtime_error("Input image does not exist: " + inputImage);
    }
    const std::string executable = executablePath(options.program);

    std::ostringstream runCommand;
    if (options.program == Program::MPI) {
        runCommand << "mpiexec -n " << options.ranks << " ";
    } else {
        runCommand << "call ";
    }
    runCommand << quoteArgument(executable) << " "
               << quoteArgument(inputImage) << " "
               << quoteArgument(outputImage) << " "
               << options.kernelSize;
    if (options.program == Program::OpenMP) {
        runCommand << " " << options.threads
                   << " " << options.schedule
                   << " " << options.chunk;
    }

    const ProcessOutput programOutput = executeCommand(runCommand.str());
    if (programOutput.exitCode != 0) {
        throw std::runtime_error(programName(options.program) +
                                 " execution failed:\n" + programOutput.text);
    }

    Result result;
    result.program = programName(options.program);
    result.image = imageFilename(inputImage);
    result.kernelSize = options.kernelSize;
    result.threads = options.program == Program::Sequential ? 1 :
        options.program == Program::OpenMP ? options.threads : options.ranks;
    result.schedule = options.program == Program::OpenMP ? options.schedule : "";
    result.chunk = options.program == Program::OpenMP ? options.chunk : -1;
    result.elapsedMilliseconds = readElapsedMilliseconds(programOutput.text);
    result.output = programOutput.text;
    return result;
}

} // namespace benchmark
