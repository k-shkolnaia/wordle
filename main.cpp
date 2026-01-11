
#include "game.h"
#include "interface.h"

int main(int argc, char* argv[]) {
    interface interface;

    if (argc > 1 && std::string(argv[1]) == "--help") {
        interface.print_rules(false);
        return 0;
    }

    if (interface.show_menu()) {
        interface.clear_all();
        game my_game;
        my_game.run();
    }
    return 0;
}