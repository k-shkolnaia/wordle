//
// Created by kseniia on 08.11.2025.
//

#include "game.h"
#include <fstream>
#include <iostream>
#include <unordered_map>
#include "constants.h"
#include "input_handler.h"
#include <thread>

std::string game::random_word() {
    std::ifstream file("../data/words.txt");
    if (!file.is_open()) {
        throw std::runtime_error("could not open file");
    }
    std::vector<std::string> words;
    std::string word;
    while (std::getline(file, word)) {
        while (!word.empty() && (word.back() == '\r' || word.back() == '\n' || word.back() == ' ')) {
            word.pop_back();
        }
        if (!word.empty()) {
            words.push_back(word);
        }
    }
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, words.size() - 1);
    int index = dist(gen);
    return words[index];
}

std::unordered_map<char, int> game::check_greens(const std::string& random, const std::string& guess,
                                           std::vector<int>& resultColors)
{
    std::unordered_map<char, int> remaining;
    auto it_random = random.begin();
    auto it_guess = guess.begin();
    auto it_color = resultColors.begin();
    for (char it : random) {
        remaining[it]++;
    }
    while (it_random != random.end() && it_guess != guess.end()) {
        if (*it_random == *it_guess) {
            *it_color = 2; //green
            remaining[*it_random]--;
        }
        ++it_random;
        ++it_guess;
        ++it_color;
    }
    return remaining;
}

void game::check_yellows(const std::string& guess, std::unordered_map<char, int>& remaining,
             std::vector<int>& resultColors)
{
    auto it_guess = guess.begin();
    auto it_color = resultColors.begin();
    while (it_guess != guess.end()) {
        if (*it_color == -1) {
            auto found = remaining.find(*it_guess);
            if (found != remaining.end() && found->second > 0) {
                *it_color = 1;
                found->second--;
            }
            else {
                *it_color = 0;
            }
        }
        ++it_guess;
        ++it_color;
    }
}

std::vector<int> game::check_guess(const std::string& guess, const std::string& random) {
    std::vector<int> resultColors (guess.size(), -1);
    auto renaming = check_greens(random, guess, resultColors);
    check_yellows(guess, renaming, resultColors);
    return resultColors;
}

void game::print_guess_with_colors(const std::string& guess, const std::vector<int>& colors) {
    for (size_t i = 0; i < guess.size(); ++i) {
        switch (colors[i]) {
            case 0: std::cout << COLOR_GREY << guess[i]; break;
            case 1: std::cout << COLOR_YELLOW << guess[i]; break;
            case 2: std::cout << COLOR_GREEN << guess[i]; break;
            default: std::cout << guess[i]; break;
        }
        std::cout << COLOR_RESET;
    }
    std::cout << std::endl;
}

std::string game::ask_for_guess() {
    std::string guess;
    while (true) {
        std::cout << ASK_FOR_GUESS << std::endl;
        std::cin >> guess;
        if (guess == "exit") {
            std::cout << THANK_U << std::endl;
            game_logger.add_to_queue(LOGGER_EXIT);
            set_game_over();
            break;
        }
        if (length_is_five(guess) && contains_letters_only(guess)) {
            return guess;
        }
        std::cout << INVALID_GUESS << std::endl;
    }

}

void game::run() {
    std::cout << GAME_STARTED << std::endl;
    game_logger.add_to_queue(GAME_STARTED);
    std::string random = random_word();
    std::thread timer_thread = std::thread(&game::timer, this);
    while (!is_game_over()) {
        std::string guess = ask_for_guess();
        guess_counter++;
        game_logger.add_to_queue("Your " + std::to_string(guess_counter) + " guess was: " + guess);
        std::vector<int> resultColors = check_guess(guess, random);
        add_guess(guess);
        print_guess_with_colors(guess, resultColors);

        if (random == guess) {
            std::cout << GUESSED << std::endl;
            game_logger.add_to_queue(LOGGER_WIN + random);
            set_game_over();
            break;
        }

        reduce_tries();
        if (get_tries() <= 0) {
            std::cout << OUT_OF_TRIES << random << std::endl;
            game_logger.add_to_queue(LOGGER_LOSE + random);
            set_game_over();
            break;
        }

        std::cout << "You have " << get_tries() << " tries remaining" << std::endl;
    }
    if (timer_thread.joinable()) timer_thread.join();
}