template <typename T>
class D_array {
protected:
    int max_size, size;
    T *arr;
public:
    D_array(int n=1): max_size(n), size(0), arr(new T[n]) {}
    ~D_array() {
        delete []arr;
        arr = nullptr;
        size = 0;
        max_size = 0;
    }
    D_array(const D_array& a):
        max_size(a.max_size), size(a.size), arr(new T[max_size]) {
        int i;
        for (i=0; i<size; i++) {
            arr[i] = a.arr[i];
        }
    }
    D_array& operator= (const D_array& a) {
        if (this == &a) { return *this;}
        T *new_arr = new T[a.max_size];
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

    D_array(D_array&& moved) {
        arr = moved.arr;
        max_size = moved.max_size;
        size = moved.size;
        moved.arr = nullptr;
        moved.size = 0; moved.max_size = 0;
    }
    D_array& operator= (D_array&& moved) {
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
    T& operator[] (int n) const {
        if (size == 0) { throw empty(); }
        if (n>=size || n < 0) { throw index(); }
        return arr[n];
    }
    int Size() const {
        return size;
    }
    bool isEmpty() const {
        return size == 0;
    }
    void push(T x) {
        if (arr == nullptr) {
            arr = new T[max_size];
        }
        if (size == max_size) {
            T *copy = new T[2*max_size]; int i;
            for (i=0; i<max_size; i++) {
                copy[i] = arr[i];
            }
            delete []arr;
            arr = copy;
            max_size = 2*max_size;
        }
        arr[size] = x;
        size++;
    }
    void pop(T x) {
        if (size == 0) { throw empty();}
        int i, j, f = 0;
        for (i = 0; i < size && !f; i++) {
            if (arr[i] == x) {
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
            std::cout << arr[i] << " ";
        }
        std::cout << std:: endl;
    }
    void clean() {
        T* new_arr = new T[max_size];
        delete []arr;
        arr = new_arr;
        size = 0;
    }
    T* get_arr() const{
        return arr;
    }
};