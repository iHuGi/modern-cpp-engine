#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <functional> // std::greater

// ============================================================================
// Custom Class for Priority Queue Testing
// ============================================================================
class Person {
    friend std::ostream& operator<<(std::ostream& os, const Person& p);
    std::string name;
    int age;

public:
    Person() : name{"Unknown"}, age{0} {}
    Person(std::string name, int age) : name{std::move(name)}, age{age} {}

    // std::priority_queue uses operator< by default to build a Max-Heap
    // (the "largest" element according to < sits at .top())
    bool operator<(const Person& rhs) const {
        return this->age < rhs.age;
    }
};

std::ostream& operator<<(std::ostream& os, const Person& p) {
    os << p.name << ":" << p.age;
    return os;
}

// ============================================================================
// Display Helper: Works with Max-Heaps, Min-Heaps, and Custom Comparators
// Passed BY VALUE intentionally so popping does not destroy caller's heap
// ============================================================================
template <typename T, typename Container, typename Compare>
void display(std::priority_queue<T, Container, Compare> pq) {
    std::cout << "[ ";
    while (!pq.empty()) {
        std::cout << pq.top() << " ";
        pq.pop();
    }
    std::cout << "] (highest priority is leftmost)" << std::endl;
}

// ============================================================================
// Test 1: Default Max-Heap Behavior with Integers
// ============================================================================
void test1() {
    std::cout << "\n--- Test 1: Default std::priority_queue (Max-Heap) -----------" << std::endl;

    std::priority_queue<int> pq;

    for (int i : {3, 5, 7, 12, 23, 12, 4, 100, 0, 3, 5, 7}) {
        pq.push(i);
    }

    std::cout << "Size: " << pq.size() << std::endl;
    if (!pq.empty()) {
        std::cout << "Top (largest): " << pq.top() << std::endl;
    }

    display(pq); // Prints in descending order as elements are popped from top

    pq.pop(); // Removes 100 and re-heapifies in O(log N)
    display(pq);
}

// ============================================================================
// Test 2: Custom Objects & Priority Ordering via operator<
// ============================================================================
void test2() {
    std::cout << "\n--- Test 2: std::priority_queue with Custom Objects (Person) -" << std::endl;

    std::priority_queue<Person> pq;
    pq.emplace("A", 10);
    pq.emplace("B", 1);
    pq.emplace("C", 14);
    pq.emplace("D", 18);
    pq.emplace("E", 7);
    pq.emplace("F", 27);

    // F:27 sits at the top because age 27 is greatest under operator<
    display(pq);
}

// ============================================================================
// Test 3: Min-Heap Configuration using std::greater<T>
// ============================================================================
void test3() {
    std::cout << "\n--- Test 3: Min-Heap via std::greater<int> ------------------" << std::endl;

    std::priority_queue<int, std::vector<int>, std::greater<int>> min_pq;

    for (int i : {3, 5, 7, 12, 23, 0, 100, 4}) {
        min_pq.push(i);
    }

    if (!min_pq.empty()) {
        std::cout << "Top (smallest): " << min_pq.top() << std::endl;
    }
    display(min_pq); // Prints in ascending order
}

// ============================================================================
// Main Execution
// ============================================================================
int main() {
    std::cout << "\n>>> SECTION 20: STD::PRIORITY_QUEUE <<<" << std::endl;

    test1();
    test2();
    test3();

    std::cout << "\n>>> DEMO FINISHED <<<\n" << std::endl;
    return 0;
}