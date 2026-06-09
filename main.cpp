/*
 *@author: Ian Saxton 
 *@date: 4/9/2025
 *@discription: This is the file where main will run
 */


#include "flightlessBird.h"
#include "ostrichLLL.h"
#include "obstacleCourseCLL.h"
#include "penguinVector.h"
#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand(time(0));  // seed RNG

    obstacleCourseCLL course;

    // OSTRICH SECTION
    ostrichLLL ostriches;
    ostriches.insert(ostrich("Speedy"));
    ostriches.insert(ostrich("Dash"));
    ostriches.insert(ostrich("Zippy"));

    course.generateRandomCourse(5, 1, 3);  // Ostrich-specific obstacles
    course.displayCourse();

    
    ostriches.raceAll(course);

    // PENGUIN SECTION
    penguinVector competitors;
    competitors.insert(penguin("Tux"));
    competitors.insert(penguin("Skipper"));
    competitors.insert(penguin("Chilly"));

    
    competitors.displayAll();

    course.generateRandomCourse(5, 4, 6);  
    course.displayCourse();              

   
    competitors.runAll(course);

    return 0;
}





