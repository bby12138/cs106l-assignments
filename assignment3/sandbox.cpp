/*
 * CS106L Assignment 3: Make a Class
 * Created by Fabio Ibanez with modifications by Jacob Roberts-Baca.
 */
#include "class.h"
#include <vector>
#include <iostream>
#include <string>
void sandbox()
{
    // STUDENT TODO: Construct an instance of your class!
    std::vector<std::string> vec = {"string", "dog", "cat"};
    StringVector strVec(vec);
    StringVector strVec1 = strVec;
    strVec.setData(4, "demo");
    strVec.getData(2);
}