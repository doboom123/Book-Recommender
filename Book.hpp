#ifndef BOOK_HPP
#define BOOK_HPP
#include <string>
#include <vector>


template <typename T>
class Book{
    private:
        const std::string _title;
        const unsigned int _pageCount;
        const T _author;
        const std::string _publishedDate;
        std::vector<T> _reviews;
        unsigned int _amountOfReviews;
        const std::vector<std::string> _genres;
        // cover will be added later when I understand how to add images
    public:
        Book();
        Book(std::string title, unsigned int pageCount, T author, unsigned int publishedDate, std::vector<T> reviews, unsigned int amountOfReviews, std::vector<std::string> genres);
        std::string getTitle();
        unsigned int getPageCount();
        T getAuthor();
        std::string getPublishedDate();
        std::vector<T> getReviews();
        unsigned int getAmountOfReviews();
        std::vector<std::string> getGenres();
        void addAReview(T review);
        void removeReview(int i);
};

template <typename T>
Book<T>::Book(){
    _title = "";
    _pageCount  = 0;
    _author = new T;
    _publishedDate = "";
    _reviews = new std::vector<T>;
    _amountOfReviews = 0;
    _genres = new std::vector<std::string>;
}

template <typename T>
Book<T>::Book(std::string title, unsigned int pageCount, T author, unsigned int publishedDate, std::vector<T> reviews, unsigned int amountOfReviews, std::vector<std::string> genres){
    _title = title;
    _pageCount = pageCount;
    _author = author;
    _publishedDate = publishedDate;
    _reviews = reviews;
    _amountOfReviews = amountOfReviews;
    _genres = genres;
}

template <typename T>
std::string Book<T>::getTitle(){
    return _title;
}

template <typename T>
unsigned int Book<T>::getPageCount(){
    return _pageCount;
}

template <typename T>
T Book<T>::getAuthor(){
    return _author;
}

template <typename T>
std::string Book<T>::getPublishedDate(){
    return _publishedDate;
}

template <typename T>
std::vector<T> Book<T>::getReviews(){
    return _reviews;
}

template <typename T>
unsigned int Book<T>::getAmountOfReviews(){
    return _amountOfReviews;
}

template <typename T>
std::vector<std::string> Book<T>::getGenres(){
    return _genres;
}

template <typename T>
void Book<T>::addAReview(T review){
    _reviews.push_back(review);
}

template <typename T>
void Book<T>::removeReview(int i){
    _reviews.remove(i);
}
#endif
