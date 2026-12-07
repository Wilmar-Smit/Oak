#include "App/App.hpp"
#include "Window/Oak_Window.hpp"
#include <format>
#include <iostream>

int main() {

    oak::App app{};

    auto initLog = app.init(new oak::Window{});

    if (!initLog.has_value()) {
        std::cout << std::format("Oak initation into error {}", initLog.error());
        return -1;
    }

    auto runLog = app.start_loop();

    if (!runLog.has_value()) {
        std::cout << std::format("Oak Runtime ran into error {}", runLog.error());
    }

    std::cout << std::format("Oak Finished runtime finished {}", *runLog);

    return 0;
}
