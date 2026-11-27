#include <cassert>
#include <csignal>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include "hw/l2_ApplicationLayer.h"
#include "hw/l4_InfrastructureLayer.h"

namespace {
const std::string OUTPUT_FILE = "test02_output.txt";
const std::string INPUT_FILE = "test02_input.txt";
}

static void generateInput() {
    std::ofstream os(INPUT_FILE);
    assert(os.is_open());
    // Проверяем обработку ошибок
    os << "unknown\n";
    os << "add passenger\n";
    os << "add foo small\n";
    os << "add passenger huge\n";
    os << "work x\n";
    os << "view x\n";
    os << "clean x\n";
    os << "save a b\n";
    os << "load nonexistent_file_xyz.bin\n";
}

static int runAirfield() {
    std::ostringstream cmd;
    cmd << "bin/airfield < " << INPUT_FILE << " > " << OUTPUT_FILE << " 2>&1";
    return std::system(cmd.str().c_str());
}

static bool checkOutput() {
    std::ifstream is(OUTPUT_FILE);
    if (!is.is_open()) return false;
    std::string content((std::istreambuf_iterator<char>(is)),
                         std::istreambuf_iterator<char>());
    // Проверяем наличие сообщений об ошибках
    bool has_unknown = content.find("unknown command") != std::string::npos;
    bool has_usage = content.find("usage:") != std::string::npos;
    bool has_load_error = content.find("cannot load") != std::string::npos;
    return has_unknown && has_usage && has_load_error;
}

int main() {
    std::cout << "Generating test input...\n";
    generateInput();

    std::cout << "Running airfield binary...\n";
    int rc = runAirfield();
    if (rc != 0) {
        std::cerr << "FAIL: airfield exited with code " << rc << "\n";
        return 1;
    }

    std::cout << "Checking output...\n";
    if (!checkOutput()) {
        std::cerr << "FAIL: output does not contain expected phrases\n";
        return 1;
    }

    std::cout << "Test 02 passed!\n";
    return 0;
}
