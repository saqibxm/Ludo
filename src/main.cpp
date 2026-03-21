#include "Application.hpp"
#include <iostream>

int main(int /*argc*/, char** /*argv*/) {
    Ludo::Application app;
    if (!app.init(1280, 720, "Ludo 3D")) {
        std::cerr << "Failed to initialise Ludo\n";
        return 1;
    }
    app.run();
    return 0;
}
