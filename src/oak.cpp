#include "App/App.hpp"
#include <format>
#include <iostream>

int main() {

    oak::App app{};

    return app.SDL_GL_Start();

    return 0;
}
