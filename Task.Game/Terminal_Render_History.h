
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