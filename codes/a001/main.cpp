#include <iostream>
#include <string>

// Base class demonstrating public, protected, and private members
class Base {
public:
    // Public members: Accessible from anywhere outside the class
    std::string publicVar;

    Base(const std::string& pub, const std::string& prot, const std::string& priv)
        : publicVar(pub), protectedVar(prot), privateVar(priv) {}

    void displayPublic() const {
        std::cout << "[Base] Public Method: Accessing all members inside the class:" << std::endl;
        std::cout << "  - publicVar: " << publicVar << std::endl;
        std::cout << "  - protectedVar: " << protectedVar << std::endl;
        std::cout << "  - privateVar: " << privateVar << std::endl;
    }

protected:
    // Protected members: Accessible within this class and by derived classes,
    // but NOT from outside (e.g., in main()).
    std::string protectedVar;

private:
    // Private members: Accessible ONLY within this class.
    // Derived classes and external code cannot access them directly.
    std::string privateVar;
};

// Derived class inheriting from Base
class Derived : public Base {
public:
    std::string derivedVar;

    Derived(const std::string& pub, const std::string& prot, const std::string& priv, const std::string& der)
        : Base(pub, prot, priv), derivedVar(der) {}

    void displayDerived() const {
        std::cout << "\n[Derived] Method: Accessing inherited members:" << std::endl;
        
        // 1. Accessing public member (Allowed)
        std::cout << "  - Accessing publicVar: " << publicVar << std::endl;

        // 2. Accessing protected member (Allowed because Derived inherits from Base)
        std::cout << "  - Accessing protectedVar: " << protectedVar << std::endl;

        // 3. Accessing private member (NOT ALLOWED - would cause compile-time error)
        // std::cout << "  - Accessing privateVar: " << privateVar << std::endl; // ERROR!
        std::cout << "  - Accessing privateVar: [Cannot access privateVar directly in Derived]" << std::endl;
    }
};

int main() {
    std::cout << "=== C++ Access Specifier Demonstration ===\n" << std::endl;

    // Create an instance of the Base class
    Base baseObj("Public Value", "Protected Value", "Private Value");

    // 1. Demonstrate access to Public members
    std::cout << "1. Accessing members from main() (External Scope):" << std::endl;
    std::cout << "  - Directly accessing baseObj.publicVar: " << baseObj.publicVar << std::endl;

    // The following lines would cause compile-time errors if uncommented:
    // std::cout << baseObj.protectedVar; // ERROR: 'protectedVar' is protected
    // std::cout << baseObj.privateVar;   // ERROR: 'privateVar' is private
    std::cout << "  - baseObj.protectedVar: [Access Denied from main()]" << std::endl;
    std::cout << "  - baseObj.privateVar:   [Access Denied from main()]\n" << std::endl;

    // Display all members from within the Base class method
    baseObj.displayPublic();

    // Create an instance of the Derived class
    Derived derivedObj("Pub-D", "Prot-D", "Priv-D", "Der-Val");

    // Display access behavior from the Derived class
    derivedObj.displayDerived();

    return 0;
}
