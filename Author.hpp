#ifndef AUHTOR_HPP
#define AUTHOR_HPP
#include <string>
#include <vector>

template <typename T>
class Author{
    private:
        std::string _name;
        int _age;
        std::string _biography;
        int _amountOfBooks;
        std::vector<T> _books;
        // add a picture of the author
    public:
        Author();
        Author(std::string name, int age, std::string bio, std::vector<T> books);
        std::string getName() const;
        int getAge() const;
        std::string getBio() const;
        int getAmountOfBooks() const;
        std::vector<T> getBooks() const;
};

template <typename T>
Author<T>::Author(){
    _name = "";
    _age = 0;
    _biography = "";
    _amountOfBooks = 0;
    _books = new std::vector<T>;
}

template <typename T>
Author<T>::Author(std::string name, int age, std::string bio, std::vector<T> books){
    _name = name;
    _age = age;
    _biography = bio;
    _books = books;
}

template <typename T>
std::string Author<T>::getName() const{
    return _name;
}

template <typename T>
int Author<T>::getAge() const{
    return _age;
}

template <typename T>
std::string Author<T>::getBio() const{
    return _biography;
}

template <typename T>
int Author<T>::getAmountOfBooks() const{
    return _books;
}

template <typename T>
std::vector<T> Author<T>::getBooks() const{
    return _books;
}
#endif