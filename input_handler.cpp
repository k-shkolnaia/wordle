//
// Created by kseniia on 06.11.2025.
//

#include "input_handler.h"

#include <iostream>
#include <ostream>

bool length_is_five(const std::string& input) {
    if (input.length() < 5) {
        std::cout << input << " is less than 5" << std::endl;
        return false;
    }
    if (input.length() > 5) {
        std::cout << input << " is greater than 5" << std::endl;
        return false;
    }
    return true;
}

bool contains_letters_only(const std::string& input) {
    return false;
}
