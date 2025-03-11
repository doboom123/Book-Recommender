#include "User.h"
#include <fstream>
using namespace std;


User::User(){
    _username = "";
    _password = "";
    _userId = "";
}


User::User(string username, string password, string userId, vector<Book> tbrList){
    _username = username;
    _password = password;
    _userId = userId;
    _tbrList = tbrList;
}


string User::getUsername() const{
    return _username;
}


string User::getPassword() const{
    return _password;
}


string User::getUserId() const{
    return _userId;
}


vector<Book> User::getTbrList() const{
    return _tbrList;
}


bool User::changeUsername(string username){
    // add code to check if username is taken and then to write a new username to the file
    ofstream fOut("login.txt");
    ifstream fIn("login.txt");

    if(fOut.fail() || fIn.fail()){
        return false;
    }

    vector<string> login;
    string temp = ""; 

    while(!fIn.eof()){
        fIn >> temp;
        login.push_back(temp);
    }

    for(string key : login){
        if (key == _username){
            key = "username_" + username;
        }

        fOut << key << endl;
    }

    _username = username;
    return true;
}


bool User::changePassword(string password){
    fstream fIn("login.txt");

    _password = password;
    return true;
}


void User::addBook(Book book){
    _tbrList.push_back(book);
}


void User::removeBook(size_t i){
    vector<Book> temp;
    for(size_t j = 0; j < _tbrList.size(); j++){
        if (j != i){
            temp.push_back(_tbrList.at(j));
        }
    }

    _tbrList = temp;
}
