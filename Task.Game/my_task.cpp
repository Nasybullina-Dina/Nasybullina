#include <iostream>
#include <string>
#include "exception.h"
#include "Queue.h"
#include "D_array.h"

/*
Нужно исправить вывод.
Ещё нужно сделать так, чтобы клавиатура помнила прошедшие буквы какими нужны выводить.
Для этого думала ассоциативный массив думаю включить. Ключом будет буква алфавита, значением будет 0/1/2, 
обозначающие соотвественно цвет, в который окрасим: 0 - красный, 1 - зелёный, 2 - жёлтый.
*/

class Game_state {
private:
    std::string Secret_word;
    std::string My_word;
public:
    Game_state(std::string secret, std::string value): Secret_word(secret), My_word(value) {}
    ~Game_state() = default;
    void new_word(Queue<std::string> q) {
        q.push(My_word);
    }
    D_array<int> check() {
        int i, j, f, value;
        D_array<int> arr(My_word.size());
        for (i=0; i<My_word.size(); i++) {
            value = Secret_word[i]==My_word[i];
            if (value == 0) {
                f = 0;
                for (j=0; j<My_word.size() && !f; j++) {
                    if (My_word[i] == Secret_word[j]) {
                        value = 2;
                        f = 1;
                    }
                }
            }
            arr.push(value);
        }    
        return arr;
    }
};

class Render {
protected:
    int height;
    int width;
public:
    Render(int h, int w): height(h), width(w) {}
    ~Render() = default;
};

class Terminal_Render: public Render {
private:
    int height_keyboard;
    int width_keyboard;
    std::string alphabet;
public:
    Terminal_Render(int h, int w, int h_k, int w_k, std::string alp): 
        Render(h, w), height_keyboard(h_k), width_keyboard(w_k), alphabet(alp) {}
    ~Terminal_Render() = default;
    void win() {
        std::cout << "\033[1;32mYou are win!\033[0m\n";
    }
    void fail() {
        std::cout << "\033[1;31mYou are fail\033[0m\n";
    }
    void not_guess(const D_array<int>& check_arr, const std::string& my_word) {
        int i;
        for (i=0; i<my_word.size(); i++) {
            if (check_arr[i] == 1) {
                std::cout << "\033[32m" << my_word[i] << "\033[0m "; 
            }
            else if (check_arr[i] == 2){
                std::cout << "\033[33m" << my_word[i] << "\033[0m "; 
            }
            else {
                std::cout << "\033[31m" << my_word[i] << "\033[0m "; 
            }
        }
        std::cout << "\n";
    }

    void keyboard() {
        int i;
        for (i=0; i<width_keyboard; i++) {
            std::cout << "-";
        }
        std::cout << "\n|";
        for (i=0; i<alphabet.size(); i++) {
            std::cout << alphabet[i] << " ";
            if (i==int(alphabet.size()/2)) {
                std::cout << "|\n|";
            }
        }
        std::cout << "    |\n";
        for (i=0; i<width_keyboard; i++) {
            std::cout << "-";
        }
        std::cout << "\033[1;1H";
    }
    void update_keyboard(const D_array<int>& check_arr, const std::string& my_word, int line) {
        int i, j, f;
        for (i=0; i<width_keyboard; i++) {
            std::cout << "-";
        }
        std::cout << "\n|";
        for (i=0; i<alphabet.size(); i++) {
            f = 0;
            for (j=0; j<my_word.size() && !f; j++) {
                if (alphabet[i] == my_word[j]) {
                    if (check_arr[j]==1) {
                        std::cout << "\033[32m" << alphabet[i] << "\033[0m "; 
                    }
                    else if (check_arr[j] == 2){
                        std::cout << "\033[33m" << alphabet[i] << "\033[0m "; 
                    }
                    else {
                        std::cout << "\033[31m" << alphabet[i] << "\033[0m "; 
                    }
                    f = 1;
                }
            }
            if (!f) {
                std::cout << alphabet[i] << " ";
            }
            if (i == int(alphabet.size()/2)) {
                std::cout << "|\n|";
            }
        }
        std::cout << "    |\n";
        for (i=0; i<width_keyboard; i++) {
            std::cout << "-";
        }
        std::cout << "\033[1;1H";
        for (i=0; i<=line; i++) {
            std::cout << "\n";
        }
    }
    bool new_game_yes_no() {
        std::cout << "Do you want to play again?\nProvide an answer in the form of Yes/yes or No/no\n";
        std::string answer;
        std::cin >> answer; 
        std::cout << "\n";
        return answer == "Yes" || answer == "yes";
    }
    void clear_and_shift() {

    }
};

void Game(Queue<std::string> words, int len_word) {
    std::string alphabet = "abcdefghijklmnopqrstuvwxyz";
    Terminal_Render render(1, 1, 4, alphabet.size() + 4, alphabet);

    std::string secret_word = words.pop();
    std::string my_word(len_word, ' ');
    int attempt = 0, total_number_of_attempts = 5;

    std::cout << "\033[2J\033[1;1H";
    std::cout << "Let`s go";
    std::cout << "\033[2J\033[1;1H\n";
    render.keyboard();
    while (attempt != total_number_of_attempts) {
        std::cin >> my_word;
        if (my_word == "finish") { std::cout << "\033[2J\033[1;1H"; return;}
        std::cout << std::flush << "\r";
        // здесь нужно подправить, чтобы вместо my_word начало выводиться render.not_guess
        Game_state game_state(secret_word, my_word);
        if (my_word == secret_word) {
            render.win();
            std::cout << "\033[2J\033[1;1H";
            if (render.new_game_yes_no()) {
                if (!words.isEmpty()) {
                    Game(words, len_word);
                    return;
                }
                else {
                    std::cout << "Not more secret words\nThanks for playing\n";
                    return;
                }
            }   
            else {
                std::cout << "Thanks for playing\n";
                return;
            }
        }
        D_array<int> check_arr = game_state.check();
        render.not_guess(check_arr, my_word);
        std::cout << "\n";
        render.update_keyboard(check_arr, my_word, attempt);
        attempt++;
    }
    if (attempt == total_number_of_attempts ) {
        render.fail();
        std::cout << "\033[2J\033[1;1H";
        if (render.new_game_yes_no()) {
            if (!words.isEmpty()) {
                Game(words, len_word);
                return;
            }
            else {
                std::cout << "Not more secret words\nThanks for playing\n";
                return;
            }
        }   
        else {
            std::cout << "Thanks for playing";
            return;
        }
    }
}

int main(void) {
    Queue<std::string> words;
    int count_word = 4;
    int len_word = 5;
    std::string arr[count_word];
    arr[0] = "world"; arr[1] = "hello"; arr[2] = "smile"; arr[3] = "prize";
    words.push_arr(arr, count_word);

    Game(words, len_word);
    return 0;
}
