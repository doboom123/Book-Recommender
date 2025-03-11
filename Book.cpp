#include "Book.h"
using namespace std;

Book::Book(){
    _title = "";
    _pageCount = 0;
    _publishedDate = 1;
    _author = "";

}

Book::Book(std::string id, std::string title, std::string author, std::string genres, std::string img, std::string description, std::string publishedDate, double rating){
    _title = title;
    _author = author;
    _publishedDate = publishedDate;
    _rating = rating;
    _genres = genres;
    _id = id;
    _img = img;
    _description = description;
}

string Book ::getTitle(){
    return _title;
}

unsigned int Book ::getPageCount(){
    return _pageCount;
}

string Book::getAuthor(){
    return _author;
}

 string Book::getPublishedDate(){
    return _publishedDate;
}

string Book ::getGenres(){
    return _genres;
}

string Book::getId(){
    return _id;
}

std::string Book::getImg(){
    return _img;
}

double Book::getRating(){
    return _rating;
}

std::string Book::getDescription(){
    return _description;
}

