#include "spellcheck.h"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <ranges>
#include <set>
#include <vector>

template <typename Iterator, typename UnaryPred>
std::vector<Iterator> find_all(Iterator begin, Iterator end, UnaryPred pred);

Corpus tokenize(std::string &source)
{
    /* TODO: Implement this method */
    auto itrVec = find_all(source.begin(), source.end(),
                           [](char c)
                           { return std::isspace(static_cast<unsigned char>(c)); });

    std::set<Token> tokens;
    std::transform(itrVec.begin(), itrVec.end() - 1, itrVec.begin() + 1,
                   std::inserter(tokens, tokens.end()),
                   [&source](auto it1, auto it2) -> Token
                   { return Token(source, it1, it2); });

    std::erase_if(tokens,
                  [](auto &token)
                  { return token.content.empty(); });
    return Corpus(tokens.begin(), tokens.end());
}

std::set<Misspelling> spellcheck(const Corpus &source, const Dictionary &dictionary)
{
    /* TODO: Implement this method */
    namespace rv = std::ranges::views;
    auto view = source | rv::filter([&dictionary](auto &token)
                                    { return !(dictionary.contains(token.content)); }) |
                rv::transform([&dictionary](auto &token)
                              {
                    auto view = dictionary | rv::filter([&token](auto& word)
                    { return levenshtein(token.content, word) == 1;});
                    std::set<std::string> suggestions(view.begin(), view.end());
                    return Misspelling{token, suggestions}; });

    auto final_view = std::set<Misspelling>(view.begin(), view.end()) | rv::filter([](auto &misspelling)
                                                                                   { return !(misspelling.suggestions.empty()); });
    return std::set<Misspelling>(final_view.begin(), final_view.end());
};

/* Helper methods */

#include "utils.cpp"