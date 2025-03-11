#ifndef REVIEW_H
#define REVIEW_H
#include "User.h"
#include <string>

class Review{
    private:
        User _author;
        std::string _review;
        double score;
    public:
        Review();
        Review(User author, std::string review, double score);
        User getUser();
        std::string getReview();
        double getScore();
        void editReview(std::string review, double score);

};

#endif