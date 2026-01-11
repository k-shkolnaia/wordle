//
// Created by kseniia on 28.12.2025.
//
#include <iostream>
#include "interface.h"
#include "constants.h"

void interface::print_header() {
    clear_all();
    std::cout << std::endl;
    std::cout << COLOR_GREEN << R"( __          __  _____   _____    _____    _       _____ )" << COLOR_RESET << std::endl;
    std::cout << COLOR_YELLOW << R"( \ \        / / |  _  | |  __ \  |  __ \  | |     |  ___|)" << COLOR_RESET << std::endl;
    std::cout << COLOR_GREEN << R"(  \ \  /\  / /  | | | | | |__) | | |  | | | |     | |__  )" << COLOR_RESET << std::endl;
    std::cout << COLOR_YELLOW << R"(   \ \/  \/ /   | | | | |  _  /  | |  | | | |     |  __| )" << COLOR_RESET << std::endl;
    std::cout << COLOR_GREEN << R"(    \  /\  /    | |_| | | | \ \  | |__| | | |___  | |___ )" << COLOR_RESET << std::endl;
    std::cout << COLOR_YELLOW << R"(     \/  \/     |_____| |_|  \_\ |_____/  |_____| |_____|)" << COLOR_RESET << std::endl;
    std::cout << std::endl;
    std::cout << COLOR_GREY << "            --- The 5-letter guessing game ---            " << COLOR_RESET << std::endl;
    std::cout << std::endl;
    std::cout << "==========================================================" << std::endl;
    std::cout << std::endl;
}

void interface::print_rules(bool can_go_back) {
    clear_all();
    std::cout << COLOR_YELLOW << "\n--- HOW TO PLAY ---" << COLOR_RESET << std::endl;
    std::cout << "1. Guess the WORDLE in 6 tries." << std::endl;
    std::cout << "2. Each guess must be a valid 5-letter word." << std::endl;
    std::cout << "3. The color of the tiles will change to show how close you were:" << std::endl;
    std::cout << COLOR_GREEN << "   [G]" << COLOR_RESET << "reen: Letter is in the word and in the correct spot." << std::endl;
    std::cout << COLOR_YELLOW << "   [Y]" << COLOR_RESET << "ellow: Letter is in the word but in the wrong spot." << std::endl;
    std::cout << COLOR_GREY << "   [G]" << COLOR_RESET << "rey: Letter is not in the word in any spot." << std::endl;
    if (can_go_back) {
        std::cout << "\nPress " << COLOR_YELLOW << "'b'" << COLOR_RESET << " to go back to menu: ";
        char c;
        while (std::cin >> c) {
            if (tolower(c) == 'b') break;
        }
    } else {
        std::cout << "\nPress " << COLOR_YELLOW << "'q'" << COLOR_RESET << " to exit: ";
        char c;
        while (std::cin >> c) {
            if (tolower(c) == 'q') break;
        }
    }


}

void interface::print_menu_options() {
    std::cout << MENU_OPTIONS << std::endl;
    std::cout << COLOR_GREEN << "[S]" << COLOR_RESET << "tart Game" << std::endl;
    std::cout << COLOR_YELLOW << "[R]" << COLOR_RESET << "ules" << std::endl;
    std::cout << COLOR_GREY << "[E]" << COLOR_RESET << "xit" << std::endl;
}

char interface::get_menu_input() {
    char choice;
    while (true) {
        std::cout << "\nYour choice: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        choice = tolower(choice);

        if (choice == 's' || choice == 'r' || choice == 'e') {
            return choice;
        }

        std::cout << COLOR_YELLOW << INVALID_MENU << COLOR_RESET << std::endl;
    }
}

void interface::clear_all() {
    std::cout << "\x1B[2J\x1B[H";

}

bool interface::show_menu() {
    while (true) {
        clear_all();
        print_header();
        print_menu_options();
        char choice = get_menu_input();

        if (choice == 's') return true;
        if (choice == 'e') return false;
        if (choice == 'r') {
            print_rules(true);
        }
    }
}

