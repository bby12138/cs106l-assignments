#include "class.h"
#include <iostream>
#include <string>
#include <vector>

StringVector::StringVector() : data(nullptr), allocateSize(0) {}

StringVector::StringVector(const std::vector<std::string> &vec) : allocateSize(vec.size())
{
    data = (allocateSize > 0) ? new std::string[allocateSize] : nullptr;
    if (data != nullptr)
        std::copy(vec.begin(), vec.end(), data);
}

StringVector::~StringVector()
{
    delete[] data;
}

StringVector::StringVector(const StringVector &other) : allocateSize(other.allocateSize)
{
    if (allocateSize > 0)
    {
        data = new std::string[allocateSize];
        std::copy(other.data, other.data + other.allocateSize, data);
    }
    else
    {
        data = nullptr;
    }
}

StringVector &StringVector::operator=(const StringVector &other)
{
    if (this != &other)
    {
        StringVector temp(other);
        std::swap(data, temp.data);
        std::swap(allocateSize, temp.allocateSize);
    }
    return *this;
}

std::string StringVector::getData()
{
    if (data == nullptr || allocateSize == 0)
    {
        throw std::domain_error("Vector is empty, no data to get");
    }
    return data[0];
}

std::string StringVector::getData(std::size_t index)
{
    if (index >= allocateSize)
    {
        throw std::domain_error("Invalid index: out of bounds");
    }
    if (data == nullptr)
    {
        throw std::domain_error("Vector has no allocated memory");
    }
    return data[index];
}

void StringVector::resizeToFit(std::size_t index)
{
    if (index < allocateSize)
        return;
    std::size_t newAllocateSize = std::max(index + 1, allocateSize * 2);
    std::string *newData = new std::string[newAllocateSize];
    if (data != nullptr && allocateSize > 0)
    {
        std::copy(data, data + allocateSize, newData);
    }
    delete[] data;
    data = newData;
    allocateSize = newAllocateSize;
}

void StringVector::setData(std::size_t index, const std::string &value)
{
    resizeToFit(index);
    data[index] = value;
}