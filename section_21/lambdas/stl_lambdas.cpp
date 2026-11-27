#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

// Represents a person with a name and age for STL sorting demonstrations.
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

// Test 1: Iterates and prints elements using std::for_each with a stateless lambda.
void test1() {
    std::cout << "\n--- Test 1 --------------------------------\n";
    std::vector<int> nums{10, 20, 30, 40, 50};

    std::for_each(nums.begin(), nums.end(), [](int num) {
        std::cout << num << " ";
    });
    std::cout << "\n";
}

// Test 2: Checks whether two triangles share the same vertices regardless of order.
void test2() {
    std::cout << "\n--- Test 2 --------------------------------\n";

    struct Point {
        int x;
        int y;
    };

    Point pt1{1, 2};
    Point pt2{4, 3};
    Point pt3{3, 5};
    Point pt4{3, 1};

    std::vector<Point> triangle1{pt1, pt2, pt3};
    std::vector<Point> triangle2{pt2, pt3, pt1};
    std::vector<Point> triangle3{pt1, pt2, pt4};

    auto same_point = [](const Point& lhs, const Point& rhs) {
        return lhs.x == rhs.x && lhs.y == rhs.y;
    };

    if (std::is_permutation(triangle1.begin(), triangle1.end(), triangle2.begin(), same_point)) {
        std::cout << "Triangle1 and Triangle2 are equivalent!\n";
    } else {
        std::cout << "Triangle1 and Triangle2 are NOT equivalent!\n";
    }

    if (std::is_permutation(triangle1.begin(), triangle1.end(), triangle3.begin(), same_point)) {
        std::cout << "Triangle1 and Triangle3 are equivalent!\n";
    } else {
        std::cout << "Triangle1 and Triangle3 are NOT equivalent!\n";
    }
}

// Test 3: Applies bonus points in-place using std::transform and a value capture.
void test3() {
    std::cout << "\n--- Test 3 --------------------------------\n";
    std::vector<int> test_scores{93, 88, 75, 68, 65};
    int bonus_points{5};

    std::transform(test_scores.begin(), test_scores.end(), test_scores.begin(),
        [bonus_points](int score) {
            return score + bonus_points;
        }
    );

    for (int score : test_scores) {
        std::cout << score << " ";
    }
    std::cout << "\n";
}

// Test 4: Removes even numbers using the classic erase-remove idiom with std::remove_if.
void test4() {
    std::cout << "\n--- Test 4 --------------------------------\n";
    std::vector<int> nums{1, 2, 3, 4, 5};

    // Note: In C++20, this can also be written concisely as:
    // std::erase_if(nums, [](int num) { return num % 2 == 0; });
    nums.erase(
        std::remove_if(nums.begin(), nums.end(), [](int num) {
            return num % 2 == 0;
        }),
        nums.end()
    );

    for (int num : nums) {
        std::cout << num << " ";
    }
    std::cout << "\n";
}

// Test 5: Sorts Person objects by name and by age using custom lambda comparators.
void test5() {
    std::cout << "\n--- Test 5 --------------------------------\n";

    std::vector<Person> people{
        {"Larry", 18},
        {"Curly", 25},
        {"Moe", 35}
    };

    // Sort alphabetically by name.
    std::sort(people.begin(), people.end(), [](const Person& lhs, const Person& rhs) {
        return lhs.get_name() < rhs.get_name();
    });

    for (const auto& p : people) {
        std::cout << p << "\n";
    }
    std::cout << "\n";

    // Sort ascending by age.
    std::sort(people.begin(), people.end(), [](const Person& lhs, const Person& rhs) {
        return lhs.get_age() < rhs.get_age();
    });

    for (const auto& p : people) {
        std::cout << p << "\n";
    }
}

// Evaluates whether every element in `nums` lies strictly between `start_value` and `end_value`.
bool in_between(const std::vector<int>& nums, int start_value, int end_value) {
    return std::all_of(nums.begin(), nums.end(), [start_value, end_value](int val) {
        return val > start_value && val < end_value;
    });
}

// Test 6: Verifies range bounds across a vector using std::all_of and std::iota.
void test6() {
    std::cout << "\n--- Test 6 --------------------------------\n";
    std::cout << std::boolalpha;

    std::vector<int> nums(10);
    std::iota(nums.begin(), nums.end(), 1); // Fills with 1..10

    for (int num : nums) {
        std::cout << num << " ";
    }
    std::cout << "\n";

    std::cout << "All between 50 and 60: " << in_between(nums, 50, 60) << "\n";
    std::cout << "All between 1 and 10:  " << in_between(nums, 1, 10) << "\n";
    std::cout << "All between 0 and 11:  " << in_between(nums, 0, 11) << "\n";
}

// Validates passwords against a fixed restricted symbol using std::all_of.
class PasswordValidator1 {
private:
    char restricted_symbol{'$'};

public:
    bool is_valid(const std::string& password) const {
        return std::all_of(password.begin(), password.end(), [this](char c) {
            return c != restricted_symbol;
        });
    }
};

// Validates passwords against multiple restricted symbols using nested STL predicates.
class PasswordValidator2 {
private:
    std::vector<char> restricted_symbols{'!', '$', '+'};

public:
    bool is_valid(const std::string& password) const {
        return std::all_of(password.begin(), password.end(), [this](char c) {
            return std::none_of(restricted_symbols.begin(), restricted_symbols.end(),
                [c](char symbol) {
                    return c == symbol;
                }
            );
        });
    }
};

// Test 7: Validates sample passwords with single-symbol and multi-symbol validators.
void test7() {
    std::cout << "\n--- Test 7 --------------------------------\n";
    std::cout << std::boolalpha;

    std::string password1{"C++Rocks"};
    std::string password2{"C++Rocks!"};
    std::string password3{"C$Rocks"};

    PasswordValidator1 validator1;
    std::cout << "Validator1 (\"" << password1 << "\"): " << validator1.is_valid(password1) << "\n";
    std::cout << "Validator1 (\"" << password3 << "\"): " << validator1.is_valid(password3) << "\n";

    PasswordValidator2 validator2;
    std::cout << "Validator2 (\"" << password1 << "\"): " << validator2.is_valid(password1) << "\n";
    std::cout << "Validator2 (\"" << password2 << "\"): " << validator2.is_valid(password2) << "\n";
    std::cout << "Validator2 (\"ModernCpp20\"): " << validator2.is_valid("ModernCpp20") << "\n";
}

int main() {
    test1();
    test2();
    test3();
    test4();
    test5();
    test6();
    test7();

    std::cout << "\n";
    return 0;
}