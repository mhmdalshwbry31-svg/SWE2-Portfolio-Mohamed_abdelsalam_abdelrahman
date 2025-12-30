#include "cafe_patterns.h"
#include <iostream>
using namespace std;

int passed = 0;
int failed = 0;

void CHECK(bool condition, const string& testName) {
    if (condition) {
        cout << "PASS: " << testName << endl;
        passed++;
    } else {
        cout << "FAILED: " << testName << endl;
        failed++;
    }
}

//////////////////////////
// Test Observer
//////////////////////////
class TestObserver : public Observer {
public:
    string lastMessage;
    void update(const string& message) override {
        lastMessage = message;
    }
};

//////////////////////////
// Tests
//////////////////////////
void testSingleton() {
    CHECK(Logger::getInstance() == Logger::getInstance(),
          "Singleton returns same instance");
}

void testFactory() {
    Beverage* coffee = BeverageFactory::createBeverage("coffee");
    Beverage* tea    = BeverageFactory::createBeverage("tea");

    CHECK(coffee != nullptr, "Factory creates Coffee");
    CHECK(tea != nullptr, "Factory creates Tea");
    
    if (coffee) {
        CHECK(coffee->getName() == "Coffee", "Coffee name correct");
        CHECK(coffee->cost() == 5.0, "Coffee cost correct");
    }
    if (tea) {
        CHECK(tea->getName() == "Tea", "Tea name correct");
        CHECK(tea->cost() == 3.0, "Tea cost correct");
    }

    delete coffee;
    delete tea;
}

void testBuilder() {
    Beverage* coffee = new Coffee();
    BeverageBuilder builder(coffee);

    builder.addExtra("Chocolate");

    CHECK(builder.getExtra() == "Chocolate",
          "Builder adds extra correctly");
          
    // Builder doesn't destroy beverage, so we must clean up
    // BUT in this design, Builder::build() returns the beverage pointer.
    // The test code provided didn't call build() properly to test the logging side-effect,
    // but just tested the 'getExtra' state.
    // We clean up 'coffee' manually.
    delete coffee;
}

void testDecorator() {
    // MilkDecorator takes ownership of the Coffee
    Beverage* drink = new MilkDecorator(new Coffee());

    CHECK(drink->getName() == "Coffee + Milk",
          "Decorator name correct");

    CHECK(drink->cost() == 6.0,
          "Decorator cost correct (5+1)");

    delete drink;
}

void testObserver() {
    Cafe cafe;
    TestObserver o1, o2;

    cafe.attach(&o1);
    cafe.attach(&o2);

    cafe.notify("New Drink");

    CHECK(o1.lastMessage == "New Drink",
          "Observer 1 received notification");

    CHECK(o2.lastMessage == "New Drink",
          "Observer 2 received notification");
}

//////////////////////////
// Main
//////////////////////////
int main() {
    cout << "Running Unit Tests...\n\n";

    testSingleton();
    testFactory();
    testBuilder(); // Creates 'New Coffee', doesn't build
    testDecorator();
    testObserver();

    cout << "\n========================\n";
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << "========================\n";

    return 0;
}
