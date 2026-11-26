#include <iostream>
#include <string>
#include <vector>
#include <functional>

class Person {
    friend std::ostream& operator<<(std::ostream& os, const Person& rhs);

private:
    std::string name;
    int age;

public:
    Person(std::string name, int age) : name{std::move(name)}, age{age} {}
    Person(const Person& rhs) = default;
    ~Person() = default;

    std::string get_name() const { return name; }
    void set_name(std::string new_name) { name = std::move(new_name); }
    int get_age() const { return age; }
    void set_age(int new_age) { age = new_age; }
};

std::ostream& operator<<(std::ostream& os, const Person& rhs) {
    os << "[Person: " << rhs.name << " : " << rhs.age << "]";
    return os;
}

// Returns a stateless lambda created inside a factory function.
auto make_lambda() {
    return []() {
        std::cout << "This lambda was made using the make_lambda function!\n";
    };
}

// Invokes a caller-supplied callback that mutates a Person instance.
void update_person(Person& person, const std::function<void(Person&)>& callback) {
    callback(person);
}

int main() {
    std::cout << "\n--- Test 1 ------------------------------\n";
    []() { std::cout << "Hi\n"; }();
    [](int x) { std::cout << x << "\n"; }(100);
    [](int x, int y) { std::cout << x + y << "\n"; }(100, 200);

    std::cout << "\n--- Test 2 ------------------------------\n";
    auto l1 = []() { std::cout << "Hi\n"; };
    l1();

    int num1{10};
    int num2{20};
    auto add_nums = [](int x, int y) { return x + y; };
    std::cout << add_nums(num1, num2) << "\n";
    std::cout << add_nums(100, 200) << "\n";

    // Mutates external variables passed by non-const reference.
    auto swap_and_scale = [](int& a, int& b) {
        a *= 100;
        b *= 5;
    };
    swap_and_scale(num1, num2);
    std::cout << "x: " << num1 << " y: " << num2 << "\n";
    std::cout << "num1: " << num1 * 100 << " num2: " << num2 << "\n";

    std::cout << "\n--- Test 3 ------------------------------\n";
    Person frank{"Frank", 25};
    auto print_by_val = [](Person p) { std::cout << p << "\n"; };
    auto print_by_cref = [](const Person& p) { std::cout << p << "\n"; };
    auto mutate_person = [](Person& p) {
        p.set_name("Larry");
        p.set_age(18);
    };

    Person larry{"Larry", 18};
    print_by_val(larry);
    print_by_cref(larry);
    print_by_val(Person{"Larry", 18});
    print_by_cref(frank);

    mutate_person(frank);
    print_by_val(frank);

    std::cout << "\n--- Test 4 ------------------------------\n";
    std::vector<int> scores{10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    auto print_above = [](const std::vector<int>& vec, int threshold) {
        std::cout << "[ ";
        for (int val : vec) {
            if (val >= threshold) {
                std::cout << val << " ";
            }
        }
        std::cout << "]\n";
    };
    print_above(scores, 60);
    print_above(scores, 80);

    std::cout << "\n--- Test 5 ------------------------------\n";
    auto created = make_lambda();
    created();

    std::cout << "\n--- Test 6 ------------------------------\n";
    // Generic lambda parameters deduce each argument type independently.
    auto show_pair = [](const auto& x, const auto& y) {
        std::cout << "x: " << x << " y: " << y << "\n";
    };
    show_pair(10, 20);
    show_pair(100.3, 200);
    show_pair(12.5, 15.54);
    show_pair(larry, Person{"Curly", 22});

    std::cout << "\n--- Test 7 ------------------------------\n";
    Person curly{"Curly", 25};
    update_person(curly, [](Person& p) {
        p.set_name("Curly");
        p.set_age(25);
    });
    std::cout << curly << "\n\n";

    return 0;
}