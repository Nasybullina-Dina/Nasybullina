#include <string>

struct exception {
protected:
    std::string message;
public:
    exception(const std::string& m): message(m) {}
    std::string str() const{
        return message;
    }
};
struct index: public exception {
    index(): exception("The index is out of the array bounds") {}
};
struct empty: public exception {
    empty(): exception("Empty") {}
};
struct not_found_el: public exception {
    not_found_el(): exception("Not found element") {}
};
