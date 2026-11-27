#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <future>
#include "hw/l2_ApplicationLayer.h"
#include "hw/l4_InfrastructureLayer.h"
#include "tp/ThreadPool.h"

class ConsoleOutput : public IOutput {
public:
    void Output(const std::string& s) const override { std::cout << s << std::endl; }
};

std::vector<std::string> split(const std::string& line) {
    std::vector<std::string> args;
    std::istringstream is(line);
    std::string word;
    while (is >> word) args.push_back(word);
    return args;
}

int main() {
    ConsoleOutput out;
    RequestJournal1 journal;
    Application app(out, journal);

    // Инициализация пула потоков (1000 потоков для стресс-теста)
    tp::ThreadPool pool(1000);

    std::vector<std::future<void>> futures;
    std::vector<std::string> save_args;

    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> args = split(line);
        if (args.empty()) continue;

        const std::string& cmd = args[0];

        // load выполняется вне пула (последовательно, до начала)
        if (cmd == "load") {
            app.performCommand(args);
            continue;
        }
        // save запоминаем для выполнения после пула
        if (cmd == "save") {
            save_args = args;
            continue;
        }

        // Остальные команды передаём в пул потоков
        // Аргументы захватываем по значению, чтобы избежать гонки данных
        auto args_copy = args;
        futures.push_back(pool.enqueue([&app, args_copy]() {
            app.performCommand(args_copy);
        }));
    }

    // Ждём завершения всех задач в пуле
    for (auto& f : futures) {
        f.get();
    }

    // save выполняется вне пула (последовательно, после всех команд)
    if (!save_args.empty()) {
        app.performCommand(save_args);
    }

    return 0;
}
