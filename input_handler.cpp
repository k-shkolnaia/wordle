//
// Created by kseniia on 06.11.2025.
//

#include "input_handler.h"
#include <algorithm>
#include <iostream>
#include <ostream>

std::string user_input() {
    std::string input;
    std::cin >> input;
    std::transform(input.begin(), input.end(), input.begin(), ::tolower);
    return input;
}

bool length_is_five(const std::string& input) {
    if (input.length() < 5) {
        return false;
    }
    if (input.length() > 5) {
        return false;
    }
    return true;
}

bool contains_letters_only(const std::string& input) {
    for (auto c : input) {
        if (!std::isalpha(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}
