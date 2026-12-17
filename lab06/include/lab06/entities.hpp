#pragma once

#include <string>

namespace lab06 {

class Book {
    int id_;
    std::string title_;
    std::string author_;
    int year_;

public:
    Book(int id, std::string title, std::string author, int year);

    int id() const;
    const std::string& title() const;
    const std::string& author() const;
    int year() const;
};

class Reader {
    int id_;
    std::string full_name_;

public:
    Reader(int id, std::string full_name);

    int id() const;
    const std::string& full_name() const;
};

}  // namespace lab06
