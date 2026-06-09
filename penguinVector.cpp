/*
 *@author Ian Saxton
 *@course CS302
 *@date 4/20/2025
 *@description the implementation of the penguin STL vector that works with the CLL
 *I didnt get this to run perfectly and unfotunally had to call it here
 */




#include "penguinVector.h"
#include "flightlessBird.h"

// Constructor
penguinVector::penguinVector() {}

// Destructor
penguinVector::~penguinVector() {
    removeAll();
}

// Insert a new penguin by dynamically allocating a copy
void penguinVector::insert(const penguin& toAdd) {
    competitors.push_back(new penguin(toAdd));
}

// Display all penguins (wrapper)
void penguinVector::displayAll() const {
    displayAll(0);
}

// Recursive display of all penguins
void penguinVector::displayAll(size_t index) const {
    if (index >= competitors.size()) return;
    competitors[index]->display();
    displayAll(index + 1);
}

// Recursive remove by name
void penguinVector::remove(size_t index, const std::string& name) {
    if (index >= competitors.size()) return;

    if (competitors[index]->getName() == name) {
        delete competitors[index];
        competitors.erase(competitors.begin() + index);
        remove(index, name);  // stay at same index due to shifting
    } else {
        remove(index + 1, name);
    }
}

// Remove all penguins (wrapper)
void penguinVector::removeAll() {
    removeAll(0);
    competitors.clear();
}

// Recursive remove all
void penguinVector::removeAll(size_t index) {
    if (index >= competitors.size()) return;
    delete competitors[index];
    removeAll(index + 1);
}
//wrapper
void penguinVector::runAll(obstacleCourseCLL& course) {
    runAll(0, course);
}
//helper
void penguinVector::runAll(size_t index, obstacleCourseCLL& course) {
    if (index >= competitors.size()) return;

    std::cout << "\nNow racing: " << competitors[index]->getName() << "\n";

    if (course.runCoursePenguin(competitors[index])) {
        std::cout << "Great work " << competitors[index]->getName() << " completed the course!\n";
    } else {
        std::cout << "Sorry " << competitors[index]->getName() << " failed the course.\n";
    }

    runAll(index + 1, course);
}


