#include <iostream>
#include "exception.h"
#include "Queue.h"
#include "D_array.h"
#include "Associative_array.h"
#include <unistd.h>

class Attempt {
protected:
    std::string value;
public:
    Attempt(std::string val = ""): value(val) {}
    ~Attempt() = default;
    std::string get() const{
        return value;
    }
    int len() const{
        return value.size();
    }
    void enter() {
        std::string x;
        std::cin >> x;
        value = x;
    }
};

class Game_state {
private:
    Attempt Secret;
    Attempt My;
public:
    Game_state(Attempt secret, Attempt value): Secret(secret), My(value) {}
    ~Game_state() = default;
    void new_word(Queue<Attempt> q) {
        q.push(My);
    }
    D_array<int> check() {
        int i, j, f, value, len = My.len();
        D_array<int> arr(len);
        for (i=0; i<len; i++) {
            value = Secret.get()[i]==My.get()[i];
            if (value == 0) {
                f = 0;
                for (j=0; j<len && !f; j++) {
                    if (My.get()[i] == Secret.get()[j]) {
                        value = 2;
                        f = 1;
                    }
                }
            }
            arr.push(value);
        }    
        return arr;
    }
    bool guessed() {
        return Secret.get()==My.get();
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
protected:
    int height_keyboard;
    int width_keyboard;
    std::string keyboard;
public:
    Terminal_Render(int h, int w, int h_k, int w_k, std::string alp): 
        Render(h, w), height_keyboard(h_k), width_keyboard(w_k), keyboard(alp) {}
    ~Terminal_Render() = default;
    void win() {
        std::cout << "\033[1;32mYou are win!\033[0m\n";
    }
    void fail() {
        std::cout << "\033[1;31mYou are fail\033[0m\n";
    }
    void not_guess(D_array<int>& check_arr, Attempt& my) {
        int i;
        for (i=0; i<my.len(); i++) {
            if (check_arr[i] == 1) {
                std::cout << "\033[32m" << my.get()[i] << "\033[0m "; 
            }
            else if (check_arr[i] == 2){
                std::cout << "\033[33m" << my.get()[i] << "\033[0m "; 
            }
            else {
                std::cout << "\033[31m" << my.get()[i] << "\033[0m "; 
            }
        }
        std::cout << std::endl;
    }
    void print_keyboard() {
        int i;
        for (i=0; i<width_keyboard; i++) {
            std::cout << "-";
        }
        std::cout << "\n|";
        for (i=0; i<keyboard.size(); i++) {
            std::cout << keyboard[i] << " ";
            if (i==int(keyboard.size()/2)) {
                std::cout << "|\n|";
            }
        }
        std::cout << "    |\n";
        for (i=0; i<width_keyboard; i++) {
            std::cout << "-";
        }
        std::cout << std::endl;
    }
    void print_one_el_keyboard(int i, int color) {
        if (color==1) {
            std::cout << "\033[32m" << keyboard[i] << "\033[0m ";
        }
        else if (color == 2) {
            std::cout << "\033[33m" << keyboard[i] << "\033[0m "; 
        }
        else if (color==0){
            std::cout << "\033[31m" << keyboard[i] << "\033[0m "; 
        }
        else {
            std::cout << keyboard[i] << "\033[0m ";
        }
    }
    void update_keyboard(D_array<int>& check_arr, Attempt& my, Associative_array<char, int>& k) {
        int i, j, f;
        for (i=0; i<width_keyboard; i++) {
            std::cout << "-";
        }
        std::cout << "\n|";
        for (i=0; i<keyboard.size(); i++) {
            f = 0;
            for (j=0; j<my.len() && !f; j++) {
                if (keyboard[i] == my.get()[j]) {
                    if (check_arr[j]==1) {
                        k.update(i, 1); 
                        std::cout << "\033[32m" << keyboard[i] << "\033[0m ";
                    }
                    else if (check_arr[j] == 2) {
                        k.update(i, 2);
                        std::cout << "\033[33m" << keyboard[i] << "\033[0m "; 
                    }
                    else {
                        k.update(i, 0);
                        std::cout << "\033[31m" << keyboard[i] << "\033[0m "; 
                    }
                    f = 1;
                }
            }
            if (!f) {
                print_one_el_keyboard(i, k.get_val(i));
            }
            if (i == int(keyboard.size()/2)) {
                std::cout << "|\n|";
            }
        }
        std::cout << "    |\n";
        for (i=0; i<width_keyboard; i++) {
            std::cout << "-";
        }
        std::cout << std::endl;
    }
    bool new_game_yes_no() {
        std::cout << "Do you want to play again?\nProvide an answer in the form of Yes/yes or No/no\n";
        std::string answer;
        std::cin >> answer; 
        std::cout << "\n";
        return answer == "Yes" || answer == "yes";
    }
    void clear_and_shift() {
        std::cout << "\033[2J\033[1;1H";
    }
    virtual void title(int n) {
        std::cout << "Let`s go! The length of the word is " << n 
        << ". Total number of chances = 5\n";
    }
    void place1_1() {
        std::cout << "\033[1;1H";
    }
    void new_str() {
        std::cout << std::endl;
    }
    void thanks() {
        std::cout << "Thanks for playing\n";
    }
    void not_more_secret() {
        std::cout << "Not more secret words\nThanks for playing\n";
    }
    void up(int chance) {
        int i;
        std::cout << "\033[1;1H";
        for (i=0; i<=chance; i++) {
            std::cout << "\n";
        }
    }
    void in_necessary_place(int chance) {
    std::cout << "\033[1;1H"; int i;
        for (i=0; i<chance; i++) {
            std::cout << "\n";
        }
    }
};

void Game(Queue<Attempt>& words, std::string Keyboard, int len) {
    Terminal_Render render(1, 1, 4, Keyboard.size() + 4, Keyboard);

    Associative_array<char, int> keyboard(Keyboard.size());
    keyboard.push_(Keyboard);

    bool again = true, finish = false;
    int sec = 2;
    while (again && !words.isEmpty() && !finish) {
        Attempt secret = words.pop();
        Attempt my;
        int chance = 0, total_number_of_chances = 5;

        render.title(len);
        sleep(sec);
        render.clear_and_shift();
        render.new_str(); 
        render.print_keyboard();
        render.place1_1();
        bool Win = false;
        while (chance != total_number_of_chances && !Win && !finish) {
            my.enter();
            if (my.get() == "finish") { 
                finish = 1;
            }
            else {
                Game_state game_state(secret, my);
                if (game_state.guessed()) {
                    render.win();
                    sleep(sec);
                    render.clear_and_shift();
                    Win = 1;                
                }
                else {
                    D_array<int> check_arr = game_state.check();
                    render.in_necessary_place(chance);
                    render.not_guess(check_arr, my);
                    render.new_str();
                    render.update_keyboard(check_arr, my, keyboard);
                    render.up(chance);
                    chance++;
                }
            }   
        }
        if (!Win && !finish) {
            render.fail();
            sleep(sec);
            render.clear_and_shift();
        }
        if (!finish) {
            again = render.new_game_yes_no();
            if (again) {
                render.clear_and_shift();
                keyboard.all(-1);
            }
        }
    }

    if (words.isEmpty()) {
        render.not_more_secret();
    }
    else {
        render.clear_and_shift();
        render.thanks();
    }
}

int main(void) {
    Queue<Attempt> words;
    int count_word = 4;
    int len_word = 5;
    D_array<Attempt> Arr(count_word);
    Arr.push(Attempt("world")); Arr.push(Attempt("hello"));
    Arr.push(Attempt("smile")); Arr.push(Attempt("prize"));

    words.push_arr(Arr.get_arr(), count_word);
    std::string alphabet = "abcdefghijklmnopqrstuvwxyz";

    Game(words, alphabet, len_word);

    return 0;
}