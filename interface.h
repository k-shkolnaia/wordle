//
// Created by kseniia on 28.12.2025.
//

#ifndef WORDLE_INTERFACE_H
#define WORDLE_INTERFACE_H

class interface {
    public:
    bool show_menu();
    void print_header();
    void print_rules(bool);
    void print_menu_options();
    char get_menu_input();
    void clear_all();
};


#endif //WORDLE_INTERFACE_H