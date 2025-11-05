#include <iostream>
#include <sstream>
#include <vector>

int main() {
    std::string word = "hello";
    std::vector wordVector (word.begin(), word.end());
    std::string guess;
    std::stringstream s = std::stringstream(guess);
    std::vector<char> resultWord (5, '-');
    std::vector<int> resultColors (5, -1);
    for (int i = 0; i < 6; i++) {
        bool guessed = std::all_of(resultColors.begin(), resultColors.end(), [](int c){ return c == 2; });
        if (guessed) {
            std::cout << "u guessed the word" << std::endl;
            break;
        }
        std::cout << "enter a word: " << std::endl;
        std::cin >> guess;
        std::vector<char> guessVector (guess.begin(), guess.end());
        //check for length and if contains only letters
        for (int index = 0; index < wordVector.size(); index++) {
            if (guessVector[index] == wordVector[index]) {
                resultWord[index] = guessVector[index];
                resultColors[index] = 2; //const green
            }
            else if (std::find(word.begin(), word.end(), guessVector[index]) != word.end()
                && guessVector[index] != wordVector[index]) {
                resultColors[index] = 1; // const yellow
            }
            else resultColors[index] = 0; // const grey
        }


        for (char c : resultWord) {
            std::cout << c;
        }
        std::cout << std::endl;
        for (int color : resultColors) {
            std::cout << color << " ";
        }
        std::cout << std::endl;
        }


    return 0;
}