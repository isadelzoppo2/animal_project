#include <iostream>

// Step 1: Base class
class Animal {
public:
    // runtime polymorphism
    virtual void speak() {
        std::cout << "Animal makes a sound" << std::endl;
    }
};

// Step 2: two derived classes
class Dog : public Animal {
public:
    // override and print
    void speak() final override {
        std::cout << "Dog barks" << std::endl;
    }
};

class Cat : public Animal {
public:
    void speak() override {
        std::cout << "Cat meows" << std::endl;
    }
};

// Step 4: final prevents further overrides
class BabyDog : public Dog {
public:
    // trying to override speak() will cause a compiler error because Dog::speak()
    // is marked final. Uncommenting the following method will not compile:
    //
    // void speak() override {
    //     std::cout << "Baby dog yelps" << std::endl;
    // }
    //
    // The failure happens because 'final' on Dog::speak prohibits any
    // subclass from overriding it. The compiler will complain with something
    // like: "error: declaration of 'speak' overrides a 'final' function".
};

// Step 5: diamond problem
class Walker : public Animal {
    // by default non-virtual inheritance causes two Animal bases
};

class Swimmer : public Animal {
};

// Uncommenting the following lines and trying to access `age` will fail
// because Amphibian will have two separate Animal subobjects, causing
// ambiguity in member lookup:
// class Amphibian : public Walker, public Swimmer {
// public:
//     int age;
// };

// Step 6: fix diamond using virtual inheritance
class WalkerV : virtual public Animal {
};

class SwimmerV : virtual public Animal {
};

class Amphibian : public WalkerV, public SwimmerV {
public:
    int age;
    void speak() override {
        // whichever Animal::speak is virtually inherited
        std::cout << "Amphibian makes croak" << std::endl;
    }
};

int main() {
    // Step 3: polymorphism test
    Animal* ptr1 = new Dog();
    Animal* ptr2 = new Cat();

    ptr1->speak(); // Dog barks
    ptr2->speak(); // Cat meows

    // Step 7: final output - create one object each
    Animal* animals[] = { new Animal(), new Dog(), new Cat(), new Amphibian() };
    for (Animal* a : animals) {
        a->speak();
    }

    // demonstrate amphbian age
    Amphibian a;
    a.age = 5; // works now because of virtual inheritance
    std::cout << "Amphibian age: " << a.age << std::endl;

    // clean up
    for (Animal* a : animals)
        delete a;
    delete ptr1;
    delete ptr2;

    return 0;
}
