#include <cassert>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "hw/l2_ApplicationLayer.h"
#include "hw/l4_InfrastructureLayer.h"

namespace {
const std::string OUTPUT_FILE = "test01_output.txt";
const std::string INPUT_FILE = "test01_input.txt";
}

static void generateInput() {
    std::ofstream os(INPUT_FILE);
    assert(os.is_open());
    // 6 запросов: 3 обычных + 3 экстренных
    os << "add passenger small\n";
    os << "add cargo medium\n";
    os << "add military small\n";
    os << "add cargo medium emergency\n";
    os << "add military medium emergency\n";
    os << "add cargo large emergency\n";
    os << "work\n";
    os << "view\n";
    os << "save t1.data\n";
    os << "clean\n";
    os << "load t1.data\n";
    os << "view\n";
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
    // Проверяем только наличие ключевых фраз (не порядок, т.к. программа недетерминированная)
    bool has_registered = content.find("Request registered") != std::string::npos;
    bool has_processed = content.find("Requests processed") != std::string::npos;
    bool has_report = content.find("Landing permission report") != std::string::npos;
    bool has_total = content.find("Total:") != std::string::npos;
    bool has_saved = content.find("Collection saved") != std::string::npos;
    bool has_cleaned = content.find("Collection cleaned") != std::string::npos;
    bool has_loaded = content.find("Loaded") != std::string::npos;
    return has_registered && has_processed && has_report && has_total &&
           has_saved && has_cleaned && has_loaded;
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

    std::cout << "Test 01 passed!\n";
    return 0;
}
