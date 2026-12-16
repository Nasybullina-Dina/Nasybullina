template <typename T, typename K>
class Associative_array {
protected:
    struct Node {
        T key;
        K value;
    };
    int max_size, size;
    Node *arr;
public:
    Associative_array(int n): max_size(n), size(0), arr(new Node[n]) {}
    ~Associative_array() {
        delete []arr;
        arr = nullptr;
        size = 0;
        max_size = 0;
    }
    Associative_array(const Associative_array& a): 
    max_size(a.max_size), size(a.size), arr(new Node[max_size]) {
        int i;
        for (i=0; i<size; i++) {
            arr[i] = a.arr[i];
        }
    }
    Associative_array& operator= (const Associative_array& a) {
        if (this == &a) { return *this;}
        Node *new_arr = new Node[a.max_size];
        int i;
        for (i=0; i<a.size; i++) {
            new_arr[i] = a.arr[i];
        }
        delete[] arr;
        max_size = a.max_size; 
        size = a.size;
        arr = new_arr;
        return *this;
    }
    Associative_array(Associative_array&& moved) {
        arr = moved.arr;
        max_size = moved.max_size;
        size = moved.size;
        moved.arr = nullptr;
        moved.size = 0; moved.max_size = 0;
    }
    Associative_array& operator= (Associative_array&& moved) {
        if (this!=&moved) {
            delete []arr;
            arr = moved.arr;
            max_size = moved.max_size;
            size = moved.size;
            moved.arr = nullptr;
            moved.size = 0; moved.max_size = 0;
        }
        return *this;
    }
    void push_(std::string alphabet) {
        int i;
        for (i=0; i<alphabet.size(); i++) {
            push(alphabet[i], -1);
        }
    }
    void all(int val) {
        int i;
        for (i=0; i<size; i++) {
            arr[i].value = val;
        }    
    }
    Node& operator[] (int n) const{
        if (size == 0) { throw empty(); }
        if (n>=size || n < 0) { throw index(); }
        return arr[n];
    }
    int Size() const{
        return size;
    }
    void push(T Key, K val) {
        if (size == max_size) {
            Node *copy = new Node[2*max_size]; int i;
            for (i=0; i<max_size; i++) {
                copy[i] = arr[i];
            }
            delete []arr;
            arr = copy;
            max_size = 2*max_size;
        }
        arr[size] = Node{ Key, val};
        size++;
    }
    void pop(T Key) {
        if (size == 0) { throw empty();}
        int i, j, f = 0;
        for (i = 0; i < size && !f; i++) {
            if (arr[i].key == Key) {
                for (j = i; j < size - 1; j++) {
                    arr[j] = arr[j + 1];
                }
                size--;
                f = 1;
            }
        }
        if (!f) {
            throw not_found_el();
        }
    }
    void print() const{
        if (size == 0) { throw empty();}
        int i;
        for (i = 0; i < size; i++) {
            std::cout << arr[i].key << " " << arr[i].value << "\n";
        }
    }
    void clean() {
        Node* new_arr = new Node[max_size];
        delete []arr;
        arr = new_arr;
        size = 0;
    }
    void update(int i, K val) {
        arr[i].value = val;
    }
    K get_val(int i) const{
        return arr[i].value;
    }
    T get_key(int i) const {
        return arr[i].key;
    }
};