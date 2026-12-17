#pragma once

#include <string>

namespace lab06 {

class Book;

class BookCriterion {
public:
    virtual ~BookCriterion() = default;

    virtual bool Matches(const Book& book) const = 0;
};

class AuthorCriterion final : public BookCriterion {
    std::string author_;

public:
    explicit AuthorCriterion(std::string author);

    bool Matches(const Book& book) const override;
};

class YearCriterion final : public BookCriterion {
    int year_;

public:
    explicit YearCriterion(int year);

    bool Matches(const Book& book) const override;
};

}  // namespace lab06
