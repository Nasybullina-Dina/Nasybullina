template <class T>
class Queue {
private:
    struct Node {
        T data;
        struct Node *next;
    };  
    Node *beg;
    Node *end;
public:
    Queue(): beg(nullptr), end(nullptr) {} 
    ~Queue() { clear();}
    Queue(const Queue<T> &b): beg(nullptr), end(nullptr) {
        Node *tmp = b.beg;
        while (tmp != nullptr) {
            push(tmp->data);
            tmp = tmp->next;
        }
    }
    Queue& operator=(const Queue<T> &b) {
        if (this == &b) { return *this;}
        clear();
        Node *tmp = b.beg;
        while (tmp != nullptr) {
            push(tmp->data);
            tmp = tmp->next;
        }   
        return *this;
    }
    Queue(Queue&& moved):
        beg(moved.beg), end(moved.end) {
        moved.beg = nullptr; moved.end = nullptr;
    }
    Queue& operator=(Queue&& moved) {
        if (this!=&moved) {
            clear();
            beg = moved.beg;
            end = moved.end;
            moved.beg = nullptr; moved.end = nullptr;
        }
        return *this;
    }
    int size() const{
        int count = 0;
        Node *tmp = beg;
        while (tmp != nullptr) {
            count++;
            tmp = tmp -> next;
        }
        return count;
    }
    bool isEmpty() const{
        return beg == nullptr;
    }
    void push(T val) {
        Node *new_node = new Node;
        new_node -> data = val;
        new_node -> next =  nullptr;
        if (end != nullptr) {
            end -> next = new_node;
            end = new_node;
            return;
        }
        beg = end = new_node;
    }
    T pop() {
        if (beg == nullptr) {
            throw empty();
        }
        Node *tmp = beg;
        T value = tmp->data;
        beg = beg ->next;
        if (beg == nullptr) {
            end = nullptr;
        }
        delete tmp;
        return value;
    }
    T peek() const{
        if (beg == nullptr) {
            throw empty();
        }
        return beg->data;
    }
    void print() const{
        if (beg == nullptr) {
            throw empty();
        }
        Node *tmp = beg;
        while (tmp != nullptr) {
            std::cout << tmp->data << " ";
            tmp = tmp->next;
        }
        std::cout << std::endl;
    }
    void clear() {
        while (beg != nullptr) {
            Node *tmp = beg;
            beg = beg -> next;
            delete tmp;
        }
        end = nullptr;
    }
};