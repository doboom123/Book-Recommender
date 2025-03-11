#ifndef AUHTOR_H
#define AUTHOR_H
#include "Book.h"
#include <string>
#include <vector>

class Author{
    private:
        std::string _name;
        int _age;
        std::string _biography;
        int _amountOfBooks;
        std::vector<Book> _books;
        // add a picture of the author
    public:
        Author();
        Author(std::string name, int age, std::string bio, std::vector<Book> Books);
        std::string getName();
        int getAge();
        std::string getBio();
        int getAmountOfBooks();
        std::vector<Book> getBooks();
};


#endif