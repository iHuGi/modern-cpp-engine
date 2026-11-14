#include <iostream>
#include <queue>
#include <list>
#include <string>

// ============================================================================
// Display Helper: Passed BY VALUE intentionally so popping does not mutate caller
// ============================================================================
template <typename T, typename Container>
void display(std::queue<T, Container> q) {
    std::cout << "[ ";
    while (!q.empty()) {
        std::cout << q.front() << " ";
        q.pop();
    }
    std::cout << "] (front is leftmost)" << std::endl;
}

// ============================================================================
// Test 1: Core FIFO Operations (push, emplace, front, back, pop, size, empty)
// ============================================================================
void test1() {
    std::cout << "\n--- Test 1: Basic std::queue Operations (Default std::deque) ---" << std::endl;

    std::queue<int> q;

    for (int i : {1, 2, 3, 4, 5}) {
        q.push(i);
    }
    display(q); // [ 1 2 3 4 5 ]

    q.push(100);
    q.emplace(200); // Constructs in-place at the back of the underlying container
    display(q);

    // Guard against empty queue before accessing front(), back(), or calling pop()
    if (!q.empty()) {
        std::cout << "Front (next out): " << q.front() << std::endl;
        std::cout << "Back  (last in):  " << q.back() << std::endl;

        q.pop(); // Removes 1 from the front (returns void)
        std::cout << "Front after pop(): " << q.front() << std::endl;
    }

    display(q);
    std::cout << "Size: " << q.size() << std::endl;

    // std::queue has no .clear() method; drain via loop
    while (!q.empty()) {
        q.pop();
    }
    std::cout << "Size after draining: " << q.size() << std::endl;
}

// ============================================================================
// Test 2: In-Place Mutation & Custom Underlying Container (std::list)
// ============================================================================
void test2() {
    std::cout << "\n--- Test 2: In-Place Mutation & List-Backed Queue ------------" << std::endl;

    std::queue<std::string, std::list<std::string>> tasks;
    tasks.emplace("First Task");
    tasks.emplace("Second Task");
    tasks.emplace("Third Task");
    display(tasks);

    // Both front() and back() return mutable references
    if (!tasks.empty()) {
        tasks.front() = "URGENT: First Task";
        tasks.back() = "FINAL: Third Task";
    }
    display(tasks);

    tasks.pop(); // Processes "URGENT: First Task"
    display(tasks);
}

// ============================================================================
// Main Execution
// ============================================================================
int main() {
    std::cout << "\n>>> SECTION 20: STD::QUEUE <<<" << std::endl;

    test1();
    test2();

    std::cout << "\n>>> DEMO FINISHED <<<\n" << std::endl;
    return 0;
}