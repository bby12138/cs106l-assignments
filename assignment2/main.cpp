/*
 * CS106L Assignment 2: Marriage Pact
 * Created by Haven Whitney with modifications by Fabio Ibanez & Jacob Roberts-Baca.
 *
 * Welcome to Assignment 2 of CS106L! Please complete each STUDENT TODO
 * in this file. You do not need to modify any other files.
 *
 */

#include <fstream>
#include <iostream>
#include <queue>
#include <set>
#include <string>
#include <unordered_set>
#include <algorithm>

std::string kYourName = "Bingyi Bai"; // Don't forget to change this!

/**
 * Takes in a file name and returns a set containing all of the applicant names as a set.
 *
 * @param filename  The name of the file to read.
 *                  Each line of the file will be a single applicant's name.
 * @returns         A set of all applicant names read from the file.
 *
 * @remark Feel free to change the return type of this function (and the function
 * below it) to use a `std::unordered_set` instead. If you do so, make sure
 * to also change the corresponding functions in `utils.h`.
 */
std::set<std::string> get_applicants(std::string filename)
{
    // STUDENT TODO: Implement this function.
    std::fstream inFile(filename);
    if (!inFile.is_open())
    {
        std::cerr << "Error: can't open the file" << std::endl;
    }
    std::set<std::string> s;
    std::string line;
    while (std::getline(inFile, line))
    {
        if (line.empty())
            continue;
        s.insert(line);
    }

    return s;
}

/**
 * Takes in a set of student names by reference and returns a queue of names
 * that match the given student name.
 *
 * @param name      The returned queue of names should have the same initials as this name.
 * @param students  The set of student names.
 * @return          A queue containing pointers to each matching name.
 */
std::queue<const std::string *> find_matches(std::string name, std::set<std::string> &students)
{
    // STUDENT TODO: Implement this function.
    std::queue<const std::string *> q;
    for (const auto &elem : students)
    {
        if (name.at(0) == elem.at(0))
        {
            size_t space_ops1 = name.find(' ');
            size_t space_ops2 = elem.find(' ');
            if (name.at(0) == elem.at(0) && name.at(space_ops1 + 1) == elem.at(space_ops2 + 1))
                q.push(&elem);
        }
    }
    return q;
}

/**
 * Takes in a queue of pointers to possible matches and determines the one true match!
 *
 * You can implement this function however you'd like, but try to do something a bit
 * more complicated than a simple `pop()`.
 *
 * @param matches The queue of possible matches.
 * @return        Your magical one true love.
 *                Will return "NO MATCHES FOUND." if `matches` is empty.
 */
std::string get_match(std::queue<const std::string *> &matches)
{
    // STUDENT TODO: Implement this function.
    if (matches.empty())
        return "NO MATCHES FOUND.";
    if (matches.size() == 1)
        return *(matches.front());
    else
    {
        int len = matches.size();
        for (int i = 0; i < len - 1; ++i)
        {
            matches.pop();
        }
        return *(matches.front());
    }
}

/* #### Please don't remove this line! #### */
#include "autograder/utils.hpp"
