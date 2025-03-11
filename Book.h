#ifndef BOOK_H
#define BOOK_H
#include <string>
#include <vector>


class Book{
    private:
        std::string _id;
        std::string _title;
        unsigned int _pageCount;
        std::string _publishedDate;
        double _rating;
        std::string _genres;
        std::string _author;
        std::string _img;
        std::string _description;
    public:
        Book(std::string id, std::string title, std::string authors, std::string genres, std::string img, std::string description, std::string publishedDate, double rating);
        Book();
        std::string getTitle();
        unsigned int getPageCount();
        std::string getAuthor();
        std::string getPublishedDate();
        std::string getGenres();
        std::string getId();
        std::string getImg();
        double getRating(); 
        std::string getDescription();
};

#endif