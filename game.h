//
// Created by kseniia on 08.11.2025.
//

#ifndef WORDLE_GAME_H
#define WORDLE_GAME_H
#include <unordered_map>
#include <vector>
#include <random>
#include <atomic>
#include <iostream>
#include <ostream>
#include <thread>
#include "logger.h"

class game {
private:
    logger game_logger;
    std::string word;
    int tries = 6;
    int guess_counter = 0;
    bool word_correct = true;
    bool word_guessed = false;
    std::atomic<bool> game_over = false;
    std::vector<std::string> guesses;
    void timer () {
        auto start = std::chrono::steady_clock::now();
        while (!is_game_over()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        auto end = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::seconds>(end - start);
        std::cout << "It took you " << duration.count() << " seconds." << std::endl;
    }

public:
    game() {
        word = random_word();
    }

    std::string get_word() { return word; }
    bool is_game_over() const { return game_over; }
    void set_game_over() { game_over = true; }
    int get_tries() const { return tries; }
    void reduce_tries() { tries--; }
    std::vector<std::string> get_guesses() const { return guesses; }
    void add_guess(const std::string& guess) { guesses.push_back(guess); }

    std::string random_word();
    std::vector<int> check_guess(const std::string&, const std::string&);
    std::unordered_map<char, int> check_greens(const std::string&, const std::string&, std::vector<int>&);
    void check_yellows(const std::string&, std::unordered_map<char, int>&, std::vector<int>&);
    void print_guess_with_colors(const std::string& guess, const std::vector<int>& colors);
    std::string ask_for_guess();
    void run();

};

#endif //WORDLE_GAME_H