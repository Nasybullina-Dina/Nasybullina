#include "Render.h"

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
        std::cout << "\033[32mAnswer: " << secret.get() << "\033[0m\n";
    }
    
    virtual void win() = 0;
    virtual void fail() = 0;
    virtual bool new_game_yes_or_no() = 0;
    virtual void title(int n, int total, std::string message) = 0;
    virtual void thanks() = 0;
    virtual void not_more_secret() = 0;
};