#ifndef REVIEW_HPP
#define REVIEW_HPP
#include <string>

template <typename T>
class Review{
    private:
        T _author;
        std::string _review;
        double _score;
    public:
        Review();
        Review(T author, std::string review, double score);
        T getUser();
        std::string getReview();
        double getScore();
        void editReview(std::string review, double score);
};

template <typename T>
Review<T>::Review(){
    _author = new T;
    std::string _review = "";
    _score = 0;
}

template <typename T>
Review<T>::Review(T author, std::string review, double score){
    _author = author;
    _review = review;
    _score = score;
}

template <typename T>
T Review<T>::getUser(){
    return _author;
}

template <typename T>
std::string Review<T>::getReview(){
    return _review;
}

template <typename T>
double Review<T>::getScore(){
    return _score;
}

template <typename T>
void Review<T>::editReview(std::string review, double score){
    _review = review;
    _score = score;
}
#endif