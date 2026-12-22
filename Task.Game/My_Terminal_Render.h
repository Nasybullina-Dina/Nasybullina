#include <functional>
#include "Terminal_Render.h"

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