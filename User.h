#ifndef USER_H
#define USER_H
#include "Book.h"
#include <string>
#include <vector>

class User{
    private:
        std::string _username;
        std::string _password;
        std::string _userId;
        // add a profile icon variable when image storage is learnt
        std::vector<Book> _tbrList;
    public:
        User();
        User(std::string username, std::string password, std::string userId, std::vector<Book> tbrList);
        std::string getUsername() const;
        std::string getPassword() const;
        std::string getUserId() const;
        std::vector<Book> getTbrList() const;
        bool changeUsername(std::string username);
        bool changePassword(std::string password);
        void addBook(Book book);
        void removeBook(std::size_t i);
};

#endif