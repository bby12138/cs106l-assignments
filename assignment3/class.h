#include <string>    // std::string
#include <vector>    // std::vector
#include <cstddef>   // std::size_t（比直接用size_t更规范）
#include <stdexcept> // 抛出异常（如索引越界）
class StringVector
{
public:
    StringVector();
    StringVector(const std::vector<std::string> &vec);
    ~StringVector();
    StringVector(const StringVector &other);
    StringVector &operator=(const StringVector &other);
    std::string getData();
    std::string getData(std::size_t index);
    void setData(std::size_t index, const std::string &value);

private:
    void resizeToFit(std::size_t index);

    std::size_t allocateSize;
    std::string *data;
};