#include <iostream>
#include "exception.h"
#include "Queue.h"
#include "D_array.h"
#include "Associative_array.h"
#include <unistd.h>
#include <functional>

class Attempt {
private:
    std::string value;
public:
    Attempt(std::string val=""): value(val) {}
    std::string get() const {
        return value;
    }
    int len() const {
        return value.size();
    }
    void enter(int n, int count) {
        std::string x;
        int f = 1, i;
        while (f) {
            std::cout << "\033[2K\r";
            std::cin >> x; 
            if (x == "finish" || x.size() == n) {
                value = x;
                f = 0;
            }
            else {
                std::cout << "\033[1;1H";
                for (i=0; i<=count; i++) {
                    std::cout << "\n";
                }
                std::cout << "The length is incorrect." << std::endl;
            }
        }   
    }
    
    bool operator==(const Attempt& a) const {
        return this->get() == a.get();
    }
    char operator[](int i) const {
        return value[i];
    }
};

template <typename T>
class Game_state {
protected:
    T Secret;
    T My;
public:
    Game_state(T secret, T value): Secret(secret), My(value) {}
    ~Game_state() = default;
    D_array<int> check() {
        int i, j, f, value, len = My.len();
        D_array<int> arr(len);
        for (i=0; i<len; i++) {
            value = Secret[i]==My[i];
            if (value == 0) {
                f = 0;
                for (j=0; j<len && !f; j++) {
                    if (My[i] == Secret[j]) {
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
        return Secret == My;
    } 
    bool finish_yes_or_no() {
        return My.get() == "finish";
    }
};

class Render {
public:
    virtual ~Render() = default;
    void clear_and_shift() {
        std::cout << "\033[2J\033[1;1H";
    }
    void new_str() {
        std::cout << std::endl;
    }
    void clear_the_string() {
        std::cout << "\033[2K\r";
    }
    void in_necessary_place(int chance) {
        int i;
        std::cout << "\033[1;1H";
        for (i=0; i<=chance; i++) {
            std::cout << "\n";
        }
    }
};

template <typename T>
class Terminal_Render: public Render {
protected:
    int height_keyboard;
    int width_keyboard;
    Associative_array<char, int> keyboard;
public:
    Terminal_Render(int h_k, int w_k, Associative_array<char, int> alp): 
        height_keyboard(h_k), width_keyboard(w_k), keyboard(alp) {}
    ~Terminal_Render() = default;
    void not_guess(D_array<int>& check_arr, T& my) {
        int i;
        for (i=0; i<my.len(); i++) {
            if (check_arr[i] == 1) {
                std::cout << "\033[32m" << my[i] << "\033[0m "; 
            }
            else if (check_arr[i] == 2){
                std::cout << "\033[33m" << my[i] << "\033[0m "; 
            }
            else {
                std::cout << "\033[31m" << my[i] << "\033[0m "; 
            }
        }
        std::cout << std::endl;
    }
    void print_one_el_keyboard(int i, int color) {
        char key = keyboard.get_key(i);
        if (color == 1) {
            std::cout << "\033[32m" << key << "\033[0m ";
        }
        else if (color == 2) {
            std::cout << "\033[33m" << key << "\033[0m "; 
        }
        else if (color == 0){
            std::cout << "\033[31m" << key << "\033[0m "; 
        }
        else if (color == -1){
            std::cout << "\033[37m" << key << "\033[0m ";
        }
    }
    void update_keyboard(D_array<int>& check_arr, T& my) {
        int i, j, f;
        for (i=0; i<my.len(); i++) {
            f = 0;
            for (j=0; j< keyboard.Size() && !f; j++) {
                if (my[i] == keyboard.get_key(j)) {
                    if (check_arr[i]==1) {
                        keyboard.update(j, 1); 
                    }
                    else if (check_arr[i] == 2) {
                        keyboard.update(j, 2);
                    }
                    else {
                        keyboard.update(j, 0);
                    }
                    f = 1;
                }
            }
        }
    }
    void print_keyboard() {
        int keyboard_size = keyboard.Size(), i;
        for (i=0; i<width_keyboard; i++) {
            std::cout << "-";
        }
        std::cout << "\n|";
        for (i=0; i<int(keyboard_size/2); i++) {
            print_one_el_keyboard(i, keyboard.get_val(i));
        }
        std::cout << "|\n|";
        for (i=int(keyboard_size/2); i<keyboard_size; i++) {
            print_one_el_keyboard(i, keyboard.get_val(i));
        }
        for (i=0; i < (width_keyboard-keyboard_size-2); i++) {
            std::cout << " ";
        }
        std::cout << "|\n";
        for (i=0; i<width_keyboard; i++) {
            std::cout << "-";
        }
    }
    void keyboard_all() {
        keyboard.all(-1);
    }
    void answer(T& secret) {
        std::cout << "Answer: " << secret.get() << std::endl;
    }

    virtual void win() = 0;
    virtual void fail() = 0;
    virtual bool new_game_yes_or_no() = 0;
    virtual void title(int n, int total, std::string message) = 0;
    virtual void thanks() = 0;
    virtual void not_more_secret() = 0;
};

class My_Terminal_Render: public Terminal_Render<Attempt> {
protected:
    std::function<void(std::string)> hints;
public:
    My_Terminal_Render(int h_k, int w_k, Associative_array<char, int> alp): 
        Terminal_Render(h_k, w_k, alp) {}
    ~My_Terminal_Render() = default;
    void win() override {
        std::cout << "\033[1;32mYou are win!\033[0m\n";
    }
    void fail() override{
        std::cout << "\033[1;31mYou are fail\033[0m\n";
    }
    bool new_game_yes_or_no() override {
        std::cout << "Do you want to play again?\nProvide an answer in the form of Yes/yes or No/no\n";
        bool f = false, flag;
        while (!f) {
            std::string answer;
            std::cin >> answer; 
            if (answer == "Yes" || answer == "yes") {
                f = true; 
                flag = true;
            }
            else if (answer == "No" || answer == "no"){
                f = true;
                flag = false;
            }    
            else {
                std::cout << "Provide an answer in the form of Yes/yes or No/no\n";
            }
        }
        return flag;
    }
    void title(int n, int total, std::string message) override {
        std::cout << "Let`s go! The length of the word is " << n << ". \nThe total number of chances = " << total << "\n";
        if (message!="") {
            hints(message);
        }
    }
    void thanks() override {
        std::cout << "Thanks for playing\n";
    }
    void not_more_secret() override {
        std::cout << "Not more secret words\n";
    }
    
    void subscribe(std::function<void(std::string)> callback) {
        hints = callback;
    }
};

class Terminal_Render_History: public My_Terminal_Render {
public:
    Terminal_Render_History(int h_k, int w_k, Associative_array<char, int> alp): 
        My_Terminal_Render(h_k, w_k, alp) {}
    ~Terminal_Render_History() = default;
    void title(int n, int total, std::string message) override {
        std::cout << "Let`s go! The number of digits is " << n << ". \nThe total number of chances = " << total << "\n";
        if (message!="") {
            hints(message);
        }
    }
    void not_more_secret() override {
        std::cout << "Not more question\n";
    }
};

template <typename T>
void Game(Queue<Attempt>& q, Associative_array<char, int>& keyboard, int len, Queue<std::string> hints) {
    T render(4, keyboard.Size() + 2, keyboard);
    render.subscribe([](std::string message){
        std::cout << message << std::endl;
    });

    bool again = true, finish = false;
    int sec = 3;
    while (again && !q.isEmpty() && !finish) {
        Attempt secret = q.pop();
        Attempt my;
        int chance = 0, total_number_of_chances = 5;

        std::string hint = "";
        if (!hints.isEmpty()) {
            chance++;
            hint = hints.pop();
        }
        render.clear_and_shift();
        render.title(len, total_number_of_chances, hint);
        if (!hints.isEmpty()) { total_number_of_chances++;}
        chance++; total_number_of_chances++;
        render.new_str();
        render.print_keyboard();
        render.in_necessary_place(chance);
        bool Win = false;
        while (chance != total_number_of_chances && !Win && !finish) {
            my.enter(len, chance);
            Game_state<Attempt> game_state(secret, my);
            if (game_state.finish_yes_or_no()) {
                finish = true;
            }
            else {
                if (game_state.guessed()) {
                    render.clear_and_shift();
                    render.win();
                    sleep(sec);
                    Win = true;                
                }
                else {
                    D_array<int> check_arr = game_state.check();
                    render.in_necessary_place(chance);
                    render.clear_the_string();
                    render.not_guess(check_arr, my);
                    render.new_str();
                    render.update_keyboard(check_arr, my);
                    render.print_keyboard();
                    chance++;
                    render.in_necessary_place(chance);
                }
            }   
        }
        if (!Win && !finish) {
            render.clear_and_shift();
            render.fail();
            render.answer(secret);
            sleep(sec);
        }
        if (!finish) {
            render.clear_and_shift();
            again = render.new_game_yes_or_no();
            if (again) {
                render.keyboard_all();
            }
        }
    }
    if (q.isEmpty()) {
        render.not_more_secret();
    }
    else {
        render.clear_and_shift();
    }
    render.thanks();
}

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
    years.push(Attempt("1812"));
    years.push(Attempt("1552"));
    years.push(Attempt("1762"));
    years.push(Attempt("1945"));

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
