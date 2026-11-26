#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

// ============================================================================
// Stateless Function Objects (Functors): Overload operator() with no state
// ============================================================================
struct SquareFunctor {
    void operator()(int x) const {
        std::cout << x * x << " ";
    }
};

template <typename T>
struct Displayer {
    void operator()(const T& data) const {
        std::cout << data << " ";
    }
};

// ============================================================================
// Stateful Function Object: Stores internal state as a member variable
// ============================================================================
class Multiplier {
private:
    int factor{};

public:
    explicit Multiplier(int factor) : factor{factor} {}

    int operator()(int value) const {
        return value * factor;
    }
};

// ============================================================================
// Main Execution
// ============================================================================
int main() {
    std::cout << "\n>>> SECTION 21: FUNCTION OBJECTS (MOTIVATION) <<<\n\n";

    std::vector<int> nums{1, 2, 3, 4, 5};
    std::vector<std::string> names{"Larry", "Moe", "Curly"};

    Displayer<int> print_int;
    Displayer<std::string> print_str;

    // 1. Stateless functor passed by value to std::for_each
    std::cout << "--- Squares (Stateless Functor) ---\n";
    std::for_each(nums.begin(), nums.end(), SquareFunctor{});
    std::cout << "\n\n";

    // 2. Stateful functor (Multiplier) mutating elements in-place via std::transform
    std::cout << "--- Multiply by 10 (Stateful Functor) ---\n";
    Multiplier times_ten{10};
    std::transform(nums.begin(), nums.end(), nums.begin(), times_ten);
    std::for_each(nums.begin(), nums.end(), print_int);
    std::cout << "\n\n";

    // 3. Printing strings with a templated functor
    std::cout << "--- Names (Templated Functor) ---\n";
    std::for_each(names.begin(), names.end(), print_str);
    std::cout << "\n\n";

    // 4. Same logic inline with a lambda (what Section 21 replaces functors with)
    int offset{5};
    std::cout << "--- Add " << offset << " Inline (Lambda Preview) ---\n";
    std::for_each(nums.begin(), nums.end(), [offset](int x) {
        std::cout << (x + offset) << " ";
    });
    std::cout << "\n\n";

    return 0;
}