//
// Created by kseniia on 04.01.2026.
//

#include "logger.h"
#include <chrono>

void logger::log() {
    while (running.load() || !guesses.empty()) {
        std::string guess;
        {
            std::lock_guard<std::mutex> lock(mutex);
            if (!guesses.empty()) {
                guess = guesses.front();
                guesses.pop();
            }
        }

        if (!guess.empty()) {
            file << current_time() << guess << std::endl;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

logger::logger() {
    file.open(make_log_filename());
    logger_thread = std::thread(&logger::log, this);
}

logger::~logger() {
    running = false;
    if (logger_thread.joinable())
        logger_thread.join();
    file.close();
}

void logger::add_to_queue(const std::string& guess) {
    std::lock_guard<std::mutex> lock(mutex);
    guesses.push(guess);
}

std::string logger::make_log_filename() {
    auto t = std::time(nullptr);
    std::tm tm = *std::localtime(&t);

    std::ostringstream oss;
    oss << "../logs/"
        << std::put_time(&tm, "%Y-%m-%d_%H-%M-%S")
        << ".log";

    return oss.str();
}

std::string logger::current_time() {
    auto t = std::time(nullptr);
    std::tm tm = *std::localtime(&t);

    std::ostringstream oss;
    oss << "[" << std::put_time(&tm, "%H:%M:%S") << "] ";
    return oss.str();
}
