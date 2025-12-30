#ifndef CAFE_PATTERNS_H
#define CAFE_PATTERNS_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

// 1. Singleton Logger
class Logger {
private:
    static Logger* instance;
    Logger() {} // Private constructor
    // Delete copy constructor and assignment operator
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
public:
    static Logger* getInstance();
    void log(const string& msg);
};

// 2. Factory Pattern
class Beverage {
public:
    virtual string getName() = 0;
    virtual double cost() = 0;
    virtual ~Beverage() {}
};

class Coffee : public Beverage {
public:
    string getName() override { return "Coffee"; }
    double cost() override { return 5.0; }
};

class Tea : public Beverage {
public:
    string getName() override { return "Tea"; }
    double cost() override { return 3.0; }
};

class BeverageFactory {
public:
    static Beverage* createBeverage(const string& type);
};

// 3. Builder Pattern
class BeverageBuilder {
protected:
    Beverage* beverage;
    string extra; 
public:
    BeverageBuilder(Beverage* b);
    BeverageBuilder* addExtra(const string& e);
    Beverage* build();
    string getExtra();
};

// 4. Decorator Pattern
class BeverageDecorator : public Beverage {
protected:
    Beverage* beverage;
public:
    BeverageDecorator(Beverage* b);
    virtual ~BeverageDecorator();
    string getName() override;
    double cost() override;
};

class MilkDecorator : public BeverageDecorator {
public:
    MilkDecorator(Beverage* b);
    string getName() override;
    double cost() override;
};

// 5. Observer Pattern
class Observer {
public:
    virtual void update(const string& message) = 0;
    virtual ~Observer() {}
};

class Customer : public Observer {
    string name;
public:
    Customer(string n);
    void update(const string& message) override;
};

class Cafe {
    vector<Observer*> customers;
public:
    void attach(Observer* c);
    void notify(const string& message);
};

#endif
