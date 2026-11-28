#include <cstddef>
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

// ============================================================================
// Test 1: Direction (explicit and implicit underlying integer values)
// ============================================================================

enum Direction { North = 1, South = 10, East, West };

// Converts a Direction enumerator into its human-readable string representation.
std::string direction_to_string(Direction direction) {
    switch (direction) {
        case North:
            return "North";
        case South:
            return "South";
        case East:
            return "East";
        case West:
            return "West";
        default:
            return "Unknown direction";
    }
}

// Demonstrates implicit integer conversion and explicit casting with unscoped enums.
void test1() {
    std::cout << "\n--- Test 1 --------------------------------\n";

    Direction direction{North};
    std::cout << "Direction: " << direction << "\n";
    std::cout << direction_to_string(direction) << "\n\n";

    direction = West;
    std::cout << "Direction: " << direction << "\n";
    std::cout << direction_to_string(direction) << "\n\n";

    // Unscoped enums do not prevent casting arbitrary out-of-range integers.
    direction = static_cast<Direction>(100);
    std::cout << "Direction (out-of-range cast): " << direction << "\n";
    std::cout << direction_to_string(direction) << "\n";
}

// ============================================================================
// Test 2: Grocery_Item (stream insertion and runtime validation)
// ============================================================================

enum Grocery_Item { Milk, Bread, Apple, Orange };

// Inserts a human-readable Grocery_Item label into an output stream.
std::ostream& operator<<(std::ostream& os, Grocery_Item grocery_item) {
    switch (grocery_item) {
        case Milk:
            os << "Milk";
            break;
        case Bread:
            os << "Bread";
            break;
        case Apple:
            os << "Apple";
            break;
        case Orange:
            os << "Orange";
            break;
        default:
            os << "Invalid item";
            break;
    }
    return os;
}

// Evaluates whether a Grocery_Item value matches a defined enumerator.
bool is_valid_grocery_item(Grocery_Item grocery_item) {
    switch (grocery_item) {
        case Milk:
        case Bread:
        case Apple:
        case Orange:
            return true;
        default:
            return false;
    }
}

// Displays all items in a grocery list alongside valid and invalid item counts.
void display_grocery_list(const std::vector<Grocery_Item>& grocery_list) {
    std::cout << "Grocery List\n=============================\n";

    std::size_t invalid_item_count{0};
    std::size_t valid_item_count{0};

    for (Grocery_Item grocery_item : grocery_list) {
        std::cout << grocery_item << "\n";

        if (is_valid_grocery_item(grocery_item)) {
            ++valid_item_count;
        } else {
            ++invalid_item_count;
        }
    }

    std::cout << "=============================\n";
    std::cout << "Valid items:   " << valid_item_count << "\n";
    std::cout << "Invalid items: " << invalid_item_count << "\n";
    std::cout << "Total items:   " << valid_item_count + invalid_item_count << "\n";
}

// Demonstrates enumerator validation and unchecked casts into a Grocery_Item list.
void test2() {
    std::cout << "\n--- Test 2 --------------------------------\n";

    std::vector<Grocery_Item> shopping_list;
    shopping_list.push_back(Apple);
    shopping_list.push_back(Apple);
    shopping_list.push_back(Milk);
    shopping_list.push_back(Orange);

    // Simulates an invalid integer cast and a valid integer cast (0 == Milk).
    int helicopter{1000};
    shopping_list.push_back(static_cast<Grocery_Item>(helicopter));
    shopping_list.push_back(static_cast<Grocery_Item>(0));

    display_grocery_list(shopping_list);
}

// ============================================================================
// Test 3: State & Sequence (stream extraction with std::underlying_type_t)
// ============================================================================

enum State { Engine_Failure, Inclement_Weather, Nominal, Unknown };
enum Sequence { Abort, Hold, Launch };

// Extracts an underlying integral value from an input stream and maps it to a State.
std::istream& operator>>(std::istream& is, State& state) {
    std::underlying_type_t<State> user_input{};
    if (!(is >> user_input)) {
        state = Unknown;
        return is;
    }

    switch (user_input) {
        case Engine_Failure:
            state = Engine_Failure;
            break;
        case Inclement_Weather:
            state = Inclement_Weather;
            break;
        case Nominal:
            state = Nominal;
            break;
        case Unknown:
        default:
            state = Unknown;
            break;
    }
    return is;
}

// Inserts a human-readable Sequence name into an output stream.
std::ostream& operator<<(std::ostream& os, Sequence sequence) {
    switch (sequence) {
        case Abort:
            os << "Abort";
            break;
        case Hold:
            os << "Hold";
            break;
        case Launch:
            os << "Launch";
            break;
        default:
            os << "Unknown";
            break;
    }
    return os;
}

// Logs the launch sequence action triggered by the current rocket state.
void initiate(Sequence sequence) {
    std::cout << "Initiate " << sequence << " sequence!\n";
}

// Reads a rocket state from standard input and dispatches the matching sequence.
void test3() {
    std::cout << "\n--- Test 3 --------------------------------\n";

    State state{Unknown};
    std::cout << "Enter rocket state (0: Engine_Failure, 1: Inclement_Weather, 2: Nominal): ";
    std::cin >> state;

    switch (state) {
        case Engine_Failure:
        case Unknown:
            initiate(Abort);
            break;
        case Inclement_Weather:
            initiate(Hold);
            break;
        case Nominal:
            initiate(Launch);
            break;
    }
}

int main() {
    test1();
    test2();
    test3();

    std::cout << "\n";
    return 0;
}