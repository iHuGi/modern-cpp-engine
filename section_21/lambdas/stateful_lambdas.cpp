#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>
#include <string>
#include <utility>

int global_x{1000};

// Test 1: Capture by value; global variables are resolved via normal name lookup.
void test1() {
    std::cout << "\n--- Test 1 --------------------------------\n";
    int local_x{100};

    auto l = [local_x]() {
        std::cout << local_x << "\n";
        std::cout << global_x << "\n";
    };
    l();
}

// Test 2: Mutable capture by value; mutates only the lambda's internal copy across calls.
void test2() {
    std::cout << "\n--- Test 2 --------------------------------\n";
    int x{100};

    auto l = [x]() mutable {
        x += 100;
        std::cout << x << "\n";
    };

    l();
    std::cout << x << "\n";

    l();
    std::cout << x << "\n";
}

// Test 3: Capture by reference; updates the outer variable directly.
void test3() {
    std::cout << "\n--- Test 3 --------------------------------\n";
    int x{100};

    auto l = [&x]() {
        x += 100;
        std::cout << x << "\n";
    };

    l();
    std::cout << x << "\n";
}

// Test 4: Default capture by value ([=]); only referenced variables are captured.
void test4() {
    std::cout << "\n--- Test 4 --------------------------------\n";
    int x{100};
    int y{200};
    [[maybe_unused]] int z{300}; // Not used inside the lambda, therefore never captured.

    auto l = [=]() mutable {
        x += 100;
        y += 100;
        std::cout << x << "\n";
        std::cout << y << "\n";
    };
    l();

    std::cout << "\n";
    std::cout << x << "\n";
    std::cout << y << "\n";
}

// Test 5: Default capture by reference ([&]); mutates all referenced outer variables.
void test5() {
    std::cout << "\n--- Test 5 --------------------------------\n";
    int x{100};
    int y{200};
    int z{300};

    auto l = [&]() {
        x += 100;
        y += 100;
        z += 100;
        std::cout << x << "\n";
        std::cout << y << "\n";
        std::cout << z << "\n";
    };
    l();

    std::cout << "\n";
    std::cout << x << "\n";
    std::cout << y << "\n";
    std::cout << z << "\n";
}

// Test 6: Default capture by value ([=]) with an explicit reference capture for `y`.
void test6() {
    std::cout << "\n--- Test 6 --------------------------------\n";
    int x{100};
    int y{200};
    int z{300};

    auto l = [=, &y]() mutable {
        x += 100;
        y += 100;
        z += 100;
        std::cout << x << "\n";
        std::cout << y << "\n";
        std::cout << z << "\n";
    };
    l();

    std::cout << "\n";
    std::cout << x << "\n";
    std::cout << y << "\n";
    std::cout << z << "\n";
}

// Test 7: Default capture by reference ([&]) with explicit value captures for `x` and `z`.
void test7() {
    std::cout << "\n--- Test 7 --------------------------------\n";
    int x{100};
    int y{200};
    int z{300};

    auto l = [&, x, z]() mutable {
        x += 100;
        y += 100;
        z += 100;
        std::cout << x << "\n";
        std::cout << y << "\n";
        std::cout << z << "\n";
    };
    l();

    std::cout << "\n";
    std::cout << x << "\n";
    std::cout << y << "\n";
    std::cout << z << "\n";
}

// Demonstrates capturing `this` inside member functions to mutate object state.
class Person {
    friend std::ostream& operator<<(std::ostream& os, const Person& rhs);

private:
    std::string name;
    int age;

public:
    Person() = default;
    Person(std::string name, int age) : name{std::move(name)}, age{age} {}
    Person(const Person& rhs) = default;
    ~Person() = default;

    std::string get_name() const { return name; }
    void set_name(std::string new_name) { name = std::move(new_name); }
    int get_age() const { return age; }
    void set_age(int new_age) { age = new_age; }

    auto change_person1() {
        return [this](std::string new_name, int new_age) {
            name = std::move(new_name);
            age = new_age;
        };
    }

    // C++20 deprecates implicit capture of `this` via [=]; explicit [=, this] is preferred.
    auto change_person2() {
        return [=, this](std::string new_name, int new_age) {
            name = std::move(new_name);
            age = new_age;
        };
    }

    auto change_person3() {
        return [&](std::string new_name, int new_age) {
            name = std::move(new_name);
            age = new_age;
        };
    }
};

std::ostream& operator<<(std::ostream& os, const Person& rhs) {
    os << "[Person: " << rhs.name << " : " << rhs.age << "]";
    return os;
}

// Test 8: Mutating a Person instance through lambdas that capture `this`.
void test8() {
    std::cout << "\n--- Test 8 --------------------------------\n";
    Person person{"Larry", 18};
    std::cout << person << "\n";

    auto change1 = person.change_person1();
    change1("Moe", 30);
    std::cout << person << "\n";

    auto change2 = person.change_person2();
    change2("Curly", 25);
    std::cout << person << "\n";

    auto change3 = person.change_person3();
    change3("Frank", 50);
    std::cout << person << "\n";
}

// Manual functor equivalent to a stateful lambda capturing `y` by value.
class Lambda {
private:
    int y;

public:
    explicit Lambda(int y) : y{y} {}

    void operator()(int x) const {
        std::cout << x + y << "\n";
    }
};

// Test 9: Side-by-side comparison between a functor class and its equivalent lambda.
void test9() {
    std::cout << "\n--- Test 9 --------------------------------\n";
    int y{100};

    Lambda lambda1{y};
    auto lambda2 = [y](int x) { std::cout << x + y << "\n"; };

    lambda1(200);
    lambda2(200);
}

// Manages a roster of Person objects and filters them via a stateful lambda predicate.
class People {
private:
    std::vector<Person> people;
    int max_people;

public:
    explicit People(int max = 10) : max_people{max} {}
    People(const People& rhs) = default;
    ~People() = default;

    void add(std::string name, int age) {
        people.emplace_back(std::move(name), age);
    }

    void set_max_people(int max) { max_people = max; }
    int get_max_people() const { return max_people; }

    // Returns up to `max_people` entries whose age strictly exceeds `max_age`.
    std::vector<Person> get_people(int max_age) const {
        std::vector<Person> result;
        int count{};

        std::copy_if(people.begin(), people.end(), std::back_inserter(result),
            [this, &count, max_age](const Person& p) {
                if (p.get_age() > max_age && count < max_people) {
                    ++count;
                    return true;
                }
                return false;
            }
        );

        return result;
    }
};

// Test 10: Combining `this`, reference capture (`&count`), and value capture (`max_age`) with std::copy_if.
void test10() {
    std::cout << "\n--- Test 10 -------------------------------\n";
    People friends;
    friends.add("Larry", 18);
    friends.add("Curly", 25);
    friends.add("Moe", 35);
    friends.add("Frank", 28);
    friends.add("James", 65);

    for (const auto& p : friends.get_people(17)) {
        std::cout << p << "\n";
    }

    std::cout << "\n";
    friends.set_max_people(3);
    for (const auto& p : friends.get_people(17)) {
        std::cout << p << "\n";
    }

    std::cout << "\n";
    for (const auto& p : friends.get_people(50)) {
        std::cout << p << "\n";
    }
}

int main() {
    test1();
    test2();
    test3();
    test4();
    test5();
    test6();
    test7();
    test8();
    test9();
    test10();

    std::cout << "\n";
    return 0;
}