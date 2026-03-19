#pragma once
#include <string>
#include <iostream>

class Movie {
private:
    std::string title;
    std::string genre;
    int year;
    int likes;
    std::string trailer;

public:
    Movie() : title{ "" }, genre{ "" }, year{ 0 }, likes{ 0 }, trailer{ "" } {}
    Movie(const std::string& title, const std::string& genre, int year, int likes, const std::string& trailer);

    // Getters
    std::string getTitle() const;
    std::string getGenre() const;
    int getYear() const;
    int getLikes() const;
    std::string getTrailer() const;

    // Setters
    void setGenre(const std::string& newGenre);
    void setYear(int newYear);
    void setLikes(int newLikes);
    void setTrailer(const std::string& newTrailer);

    // Operators
    bool operator==(const Movie& other) const;

    friend std::istream& operator>>(std::istream& is, Movie& movie);
    friend std::ostream& operator<<(std::ostream& os, const Movie& movie);
};

