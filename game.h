//
// Created by kseniia on 08.11.2025.
//

#ifndef WORDLE_GAME_H
#define WORDLE_GAME_H
#include <unordered_map>
#include <vector>


const std::string precise = "GREEN";
const std::string correct = "YELLOW";
const std::string wrong = "GREY";

class game {
private:
    std::string word;
    int tries = 6;
    bool word_correct = true;
    bool word_guessed = false;
    bool game_over = false;
    std::vector<std::string> guesses;

public:
    std::string random_word();
    std::vector<int> check_guess(const std::string&, const std::string&);
    std::unordered_map<char, int> check_greens(const std::string&, const std::string&, std::vector<int>&);
    std::vector<char> check_yellows(const std::string&, std::unordered_map<char, int>&, std::vector<int>&);

};




#endif //WORDLE_GAME_H