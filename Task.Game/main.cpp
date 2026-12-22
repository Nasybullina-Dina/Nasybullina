#include <iostream>

#include "exception.h"
#include "Queue.h"
#include "Associative_array.h"
#include "D_array.h"

#include "Attempt.h"
#include "My_Terminal_Render.h"
#include "Terminal_Render_History.h"
#include "Game.h"

void game_wordle() {
    Queue<Attempt> words;
    int len = 5;
    words.push(Attempt("pizza")); words.push(Attempt("point"));
    words.push(Attempt("world")); words.push(Attempt("start"));

    std::string alphabet = "abcdefghijklmnopqrstuvwxyz";
    Associative_array<char, int> keyboard(alphabet.size());
    keyboard.push_(alphabet);

    Queue<std::string> hints;
    Game<My_Terminal_Render>(words, keyboard, len, hints);
}

void game_history() {
    Queue<Attempt> years;
    int len = 4;
    years.push(Attempt("1812")); years.push(Attempt("1552"));
    years.push(Attempt("1762")); years.push(Attempt("1945"));

    std::string numbers = "0123456789";
    Associative_array<char, int> keyboard(numbers.size());
    keyboard.push_(numbers);

    Queue<std::string> hints;
    hints.push("The date of the Patriotic War");
    hints.push("The capture of Kazan");
    hints.push("The coup of Catherine the Second");
    hints.push("Victory in the Great Patriotic War");
    Game<Terminal_Render_History>(years, keyboard, len, hints);   
}

int main(void) {
    std::cout << "Wordle or test of history?" << std::endl;
    std::string x;
    int f = 0;
    while (!f) {
        std::cin >> x;
        if (x == "wordle" || x == "Wordle") {
            game_wordle();
            f = 1;
        }
        else if (x == "history" || x == "History" || x == "test") {
            game_history(); 
            f = 1;
        }
        else if (x == "finish") {
            f = 1;
        }
        else {
            std::cout << "Incorrect answer" << std::endl;
        }
    }
    return 0;
}