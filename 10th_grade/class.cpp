#include <iostream>
#include <string>

using namespace std;

class Animal
{
private: 
    string name;
    int age;
    double weight;
    bool isHungry;

public:
    Animal(const string &name, int age, double weight) {
        if(name.length() == 0) {
            throw invalid_argument("name must not be empty");
        } else this->name=name;
        
        if(age < 0) {
            throw invalid_argument("age must be non-negative");
        } else this->age=age;
        
        if(weight<0) { 
            throw invalid_argument("weight must be non-negative");
        } else this->weight=weight;
        
        isHungry = false;
    }

    string getName() const{
        return name;
    };
    int getAge() const{
        return age;
    }
    double getWeight() const{
        return weight;
    }
    bool getHungerStatus() const{
        return isHungry;
    }

    void setName(const string &name){
        if (name.empty()){
            throw invalid_argument("Name cannot be empty.");
        }
        else{
            this->name = name;
        }
    }
    void setAge(int age){
        if (age < 0){
            throw invalid_argument("Age must be non-negative.");
        }
        else{
            this->age = age;
        }
    }
    void setWeight(double weight){
        if (weight < 0){
            throw invalid_argument("Weight must be non-negative.");
        }
        else{
            this->weight = weight;
        }
    }

    void feed(){
        isHungry = false;
    };
    void sleep(){
        isHungry = true;
    }
};

class Dog : public Animal
{
private:
    string breed;
    bool isGoodBoy = true;

public:
    Dog(const string &name, int age, double weight, const string &breed) : Animal(name,age,weight) {
        if(breed.length() == 0){
            throw invalid_argument("breed must not be empty");
        }else this->breed=breed;
        
        isGoodBoy=true;
    }

    void bark() const{
        cout << "Woof!" << endl;
    }
    void wagTail() const{
        cout << "Dog is wagging its tail!" << endl;
    }

    string getBreed() const{
        return breed;
    }

    void setBreed(const string &breed){
        if (breed.empty()){
            throw invalid_argument("Breed cannot be empty.");
        }else this->breed=breed;
    }
};

class Cat : public Animal
{
private:
    bool isIndoor;
    int livesLeft = 9;

public:
Cat(const string &name, int age, double weight, bool isIndoor) : Animal(name,age,weight) {
        this->isIndoor=isIndoor;
        livesLeft=9;
}

    void meow(){
        cout << "Meow!" << endl;
    }
    void purr(){
        cout << "Cat is purring..." << endl;
    }

    bool getIsIndoor(){
        return isIndoor;
    }

    void setIsIndoor(bool isIndoor){
        this->isIndoor = isIndoor;
    }

    int getLivesLeft(){
        return livesLeft;
    }
};