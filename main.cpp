#include <iostream>
#include <sstream>
#include <vector>

#include "game.h"
#include "input_handler.h"
int main() {
    game my_game;
    std::string random = my_game.get_word();
    while (!my_game.is_game_over()) {
        std::cout << "please enter your guess" << std::endl;
        std::string guess = user_input();
        if (!length_is_five(guess) || !contains_letters_only(guess)) {
            std::cout << guess << " is not a valid guess (length is not five or contains not letters only)" << std::endl;
            continue;
        }

        std::vector<int> colors = my_game.check_guess(guess, random);
        my_game.add_guess(guess);
        my_game.print_guess_with_colors(guess, colors);

        if (random == guess) {
            std::cout << "you guessed the word!" << std::endl;
            my_game.set_game_over();
            break;
        }
        my_game.reduce_tries();
        if (my_game.get_tries() <= 0) {
            std::cout << "you are out of tries, game over! the word was " << random << std::endl;
            my_game.set_game_over();
            break;
        }

        std::cout << "you have " << my_game.get_tries() << " tries remaining" << std::endl;

    }
}