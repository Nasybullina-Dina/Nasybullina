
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