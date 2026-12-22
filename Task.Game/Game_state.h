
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