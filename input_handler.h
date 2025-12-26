//
// Created by kseniia on 06.11.2025.
//

#ifndef WORDLE_INPUT_HANDLER_H
#define WORDLE_INPUT_HANDLER_H
#include <string>

std::string user_input();
bool length_is_five(const std::string&);
bool contains_letters_only(const std::string&);


#endif //WORDLE_INPUT_HANDLER_H