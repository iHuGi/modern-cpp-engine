#include <iostream>
#include <stack>
#include <vector>
#include <list>
#include <string>

// ============================================================================
// Display Helper: Passed BY VALUE intentionally so popping does not mutate caller
// ============================================================================
template <typename T, typename Container>
void display(std::stack<T, Container> s) {
    std::cout << "[ ";
    while (!s.empty()) {
        std::cout << s.top() << " ";
        s.pop();
    }
    std::cout << "] (top is leftmost)" << std::endl;
}

// ============================================================================
// Test 1: Core LIFO Operations (push, emplace, top, pop, size, empty)
// ============================================================================
void test1() {
    std::cout << "\n--- Test 1: Basic std::stack Operations (Default std::deque) ---" << std::endl;

    std::stack<int> s;

    for (int i : {1, 2, 3, 4, 5}) {
        s.push(i);
    }
    display(s); // [ 5 4 3 2 1 ]

    s.push(100);
    s.emplace(200); // Constructs in-place at the top of the underlying container
    display(s);

    // Always inspect top() BEFORE calling pop(), and guard against empty stack
    if (!s.empty()) {
        std::cout << "Current top: " << s.top() << std::endl;
        s.pop(); // Removes 200 (returns void)
        std::cout << "Top after pop(): " << s.top() << std::endl;
    }

    display(s);
    std::cout << "Size: " << s.size() << std::endl;

    // std::stack has no .clear() method; drain via loop
    while (!s.empty()) {
        s.pop();
    }
    std::cout << "Size after draining: " << s.size() << std::endl;
}

// ============================================================================
// Test 2: Custom Underlying Containers (std::vector & std::list) & Objects
// ============================================================================
void test2() {
    std::cout << "\n--- Test 2: Explicit Underlying Containers & Strings ---------" << std::endl;

    // Backed by contiguous std::vector instead of std::deque
    std::stack<int, std::vector<int>> vec_stack;
    vec_stack.push(10);
    vec_stack.push(20);
    vec_stack.push(30);
    std::cout << "Vector-backed stack: ";
    display(vec_stack);

    // Backed by doubly-linked std::list
    std::stack<std::string, std::list<std::string>> list_stack;
    list_stack.emplace("Bottom");
    list_stack.emplace("Middle");
    list_stack.emplace("Top");
    std::cout << "List-backed stack:   ";
    display(list_stack);

    // Mutate top element directly in-place (top() returns a non-const reference)
    if (!list_stack.empty()) {
        list_stack.top() = "Updated Top";
    }
    std::cout << "After mutating top:  ";
    display(list_stack);
}

// ============================================================================
// Main Execution
// ============================================================================
int main() {
    std::cout << "\n>>> SECTION 20: STD::STACK <<<" << std::endl;

    test1();
    test2();

    std::cout << "\n>>> DEMO FINISHED <<<\n" << std::endl;
    return 0;
}