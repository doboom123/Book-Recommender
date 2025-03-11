#ifndef USER_HPP
#define USER_HPP
#include <string>
#include <vector>
#include <fstream>

template <typename T>
class User{
    private:
        std::string _username;
        std::string _password;
        std::string _displayName;
        // add a profile icon variable when image storage is learnt
        std::vector<T> _tbrList;
    public:
        User();
        User(std::string username, std::string password, std::string displayName, std::vector<T> tbrList);
        std::string getUsername() const;
        std::string getPassword() const;
        std::string getDisplayName() const;
        std::vector<T> getTbrList() const;
        void changeUsername(std::string username);
        void changePassword(std::string password);
        void changeDisplayName(std::string displayName);
        void addBook(T book);
        void removeBook(int i);
};

template <typename T>
User<T>::User(){
    _username = "";
    _password = "";
    _displayName = "";
    _tbrList = new std::vector<T>;
}

template <typename T>
User<T>::User(std::string username, std::string password, std::string displayName, std::vector<T> tbrList){
    _username = username;
    _password = password;
    _displayName = displayName;
    _tbrList = tbrList;
}

template <typename T>
std::string User<T>::getUsername() const{
    return _username;
}

template <typename T>
std::string User<T>::getPassword() const{
    return _password;
}

template <typename T>
std::string User<T>::getDisplayName() const{
    return _displayName;
}

template <typename T>
std::vector<T> User<T>::getTbrList() const{
    return _tbrList;
}

template <typename T>
void User<T>::changeUsername(std::string username){
    // add code to check if username is taken and then to write a new username to the file

    _username = username;
}

template <typename T>
void User<T>::changePassword(std::string password){
    // add code to change the password in the file

    _password = password;
}

template <typename T>
void User<T>::changeDisplayName(std::string displayName){
    _displayName = displayName;
}

template <typename T>
void User<T>::addBook(T book){
    _tbrList.pushback(book);
}

template <typename T>
void User<T>::removeBook(int i){
    _tbrList.remove(i);
}


#endif