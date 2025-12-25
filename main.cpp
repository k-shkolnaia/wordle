#include <iostream>
#include <sstream>
#include <vector>

#include "game.h"
#include "input_handler.h"
int main() {
    game game;
    std::string random = game.get_word();
    while (!game.is_game_over()) {
        std::string guess = user_input();
        if (!length_is_five(guess) || !contains_letters_only(guess)) {
            std::cout << guess << " is not a valid guess (length is not five or contains not letters only)" << std::endl;
            continue;
        }

        std::vector<int> colors = game.check_guess(guess, random);
        game.add_guess(guess);
        game.reduce_tries();

        if (guess == random) {
            game.set_game_over();
            std::cout << "you guessed the word!" << std::endl;
        }
        else if (game.get_tries() <= 0) {
            std::cout << "you are out of tries, game over! the word was " << random << std::endl;
            game.set_game_over();
        }
    }
}