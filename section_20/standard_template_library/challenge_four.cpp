#include <iostream>
#include <stack>
#include <queue>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>

// ============================================================================
// Palindrome Validator using std::queue (FIFO) + std::stack (LIFO)
// ============================================================================
bool is_palindrome(const std::string& str) {
    std::stack<char> s;
    std::queue<char> q;

    // 1. Filter alphabetic characters and normalize to uppercase
    for (char c : str) {
        const auto uc = static_cast<unsigned char>(c);
        if (std::isalpha(uc)) {
            const char normalized = static_cast<char>(std::toupper(uc));
            s.push(normalized); // LIFO: reads backward
            q.push(normalized); // FIFO: reads forward
        }
    }

    // 2. Compare forward stream (queue) against reverse stream (stack)
    while (!q.empty()) {
        if (q.front() != s.top()) {
            return false;
        }
        q.pop();
        s.pop();
    }

    return true;
}

// ============================================================================
// Main Execution
// ============================================================================
int main() {
    const std::vector<std::string> test_strings{
        "a", "aa", "aba", "abba", "abbcbba", "ab", "abc", "radar", "bob", "ana",
        "avid diva", "Amore, Roma", "A Toyota's a toyota", "A Santa at NASA", "C++",
        "A man, a plan, a cat, a ham, a yak, a yam, a hat, a canal-Panama!",
        "This is a palindrome", "palindrome"
    };

    std::cout << std::boolalpha;
    std::cout << "\n>>> SECTION 20: CHALLENGE 4 (STACK & QUEUE PALINDROME) <<<\n\n";
    std::cout << std::setw(10) << std::left << "Result" << "String\n"
              << std::string(75, '-') << '\n';

    for (const auto& s : test_strings) {
        std::cout << std::setw(10) << std::left << is_palindrome(s) << s << '\n';
    }

    std::cout << std::endl;
    return 0;
}