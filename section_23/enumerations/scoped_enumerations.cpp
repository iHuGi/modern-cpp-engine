#include <cstddef>
#include <iostream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// ============================================================================
// Test 1: Grocery_Item (scoped enum with explicit underlying values)
// ============================================================================

enum class Grocery_Item { Milk = 350, Bread = 250, Apple = 132, Orange = 100 };

// Inserts a Grocery_Item label and its underlying integral value into an output stream.
std::ostream& operator<<(std::ostream& os, Grocery_Item grocery_item) {
    const auto value = static_cast<std::underlying_type_t<Grocery_Item>>(grocery_item);

    switch (grocery_item) {
        case Grocery_Item::Milk:
            os << "Milk";
            break;
        case Grocery_Item::Bread:
            os << "Bread";
            break;
        case Grocery_Item::Apple:
            os << "Apple";
            break;
        case Grocery_Item::Orange:
            os << "Orange";
            break;
        default:
            os << "Invalid item";
            break;
    }

    os << " : " << value;
    return os;
}

// Evaluates whether a Grocery_Item matches a defined enumerator.
bool is_valid_grocery_item(Grocery_Item grocery_item) {
    switch (grocery_item) {
        case Grocery_Item::Milk:
        case Grocery_Item::Bread:
        case Grocery_Item::Apple:
        case Grocery_Item::Orange:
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

// Demonstrates type safety and explicit casting with scoped enums.
void test1() {
    std::cout << "\n--- Test 1 --------------------------------\n";

    std::vector<Grocery_Item> shopping_list;
    shopping_list.push_back(Grocery_Item::Apple);
    shopping_list.push_back(Grocery_Item::Milk);
    shopping_list.push_back(Grocery_Item::Orange);

    // Simulates an out-of-range integer cast and a valid underlying value cast (350 == Milk).
    int helicopter{1000};
    shopping_list.push_back(static_cast<Grocery_Item>(helicopter));
    shopping_list.push_back(static_cast<Grocery_Item>(350));

    display_grocery_list(shopping_list);
}

// ============================================================================
// Test 2: Player (nested scoped enums inside a class)
// ============================================================================

// Represents a game character with scoped action mode and movement direction.
class Player {
    friend std::ostream& operator<<(std::ostream& os, const Player& p);

public:
    enum class Mode { Attack, Defense, Idle };
    enum class Direction { North, South, East, West };

    Player(std::string name, Mode mode, Direction direction)
        : name{std::move(name)}, mode{mode}, direction{direction} {}

    std::string get_name() const { return name; }
    void set_name(std::string new_name) { name = std::move(new_name); }

    Mode get_mode() const { return mode; }
    void set_mode(Mode new_mode) { mode = new_mode; }

    Direction get_direction() const { return direction; }
    void set_direction(Direction new_direction) { direction = new_direction; }

private:
    std::string name;
    Mode mode;
    Direction direction;
};

// Converts a Player::Mode enumerator into its string representation.
std::string get_player_mode(Player::Mode mode) {
    switch (mode) {
        case Player::Mode::Attack:
            return "Attack";
        case Player::Mode::Defense:
            return "Defense";
        case Player::Mode::Idle:
            return "Idle";
        default:
            return "Unknown";
    }
}

// Converts a Player::Direction enumerator into its string representation.
std::string get_player_direction(Player::Direction direction) {
    switch (direction) {
        case Player::Direction::North:
            return "North";
        case Player::Direction::South:
            return "South";
        case Player::Direction::East:
            return "East";
        case Player::Direction::West:
            return "West";
        default:
            return "Unknown";
    }
}

// Inserts a formatted summary of a Player instance into an output stream.
std::ostream& operator<<(std::ostream& os, const Player& p) {
    os << "Player name:      " << p.get_name() << "\n"
       << "Player mode:      " << get_player_mode(p.get_mode()) << "\n"
       << "Player direction: " << get_player_direction(p.get_direction()) << "\n";
    return os;
}

// Instantiates sample Player objects using nested scoped enumerations.
void test2() {
    std::cout << "\n--- Test 2 --------------------------------\n";

    Player p1{"Cloud Strife", Player::Mode::Attack, Player::Direction::North};
    Player p2{"Tifa Lockhart", Player::Mode::Defense, Player::Direction::West};
    Player p3{"Sephiroth", Player::Mode::Idle, Player::Direction::South};

    std::cout << p1 << "\n";
    std::cout << p2 << "\n";
    std::cout << p3 << "\n";
}

int main() {
    test1();
    test2();

    std::cout << "\n";
    return 0;
}