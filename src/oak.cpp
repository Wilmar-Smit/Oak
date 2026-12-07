#include "App/App.hpp"
#include "Window/Oak_Window.hpp"
#include <format>
#include <iostream>

int main() {

    oak::App app{};

    return app.SDL_Start();
}
