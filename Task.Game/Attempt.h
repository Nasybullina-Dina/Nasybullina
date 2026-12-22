#include <string>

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