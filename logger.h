//
// Created by kseniia on 04.01.2026.
//

#ifndef WORDLE_LOGGER_H
#define WORDLE_LOGGER_H
#include <fstream>
#include <queue>
#include <thread>


class logger {
private:
    std::ofstream file;
    std::atomic<bool> running = true;
    std::queue<std::string> guesses;
    std::thread logger_thread;
    std::mutex mutex;

    void log();

public:
    logger();

    ~logger();

    void add_to_queue(const std::string&);
    std::string make_log_filename();
    std::string current_time();
};

#endif //WORDLE_LOGGER_H