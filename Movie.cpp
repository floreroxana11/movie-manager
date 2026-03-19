#include "Movie.h"

Movie::Movie(const std::string& title, const std::string& genre, int year, int likes, const std::string& trailer)
    : title{ title }, genre{ genre }, year{ year }, likes{ likes }, trailer{ trailer } {
}

std::string Movie::getTitle() const {
    return title;
}

std::string Movie::getGenre() const {
    return genre;
}

int Movie::getYear() const {
    return year;
}

int Movie::getLikes() const {
    return likes;
}

std::string Movie::getTrailer() const {
    return trailer;
}

void Movie::setGenre(const std::string& newGenre) {
    genre = newGenre;
}

void Movie::setYear(int newYear) {
    year = newYear;
}

void Movie::setLikes(int newLikes) {
    likes = newLikes;
}

void Movie::setTrailer(const std::string& newTrailer) {
    trailer = newTrailer;
}

bool Movie::operator==(const Movie& other) const {
    return title == other.title;
}

std::istream& operator>>(std::istream& is, Movie& movie) {
    std::getline(is, movie.title, ',');
    std::getline(is, movie.genre, ',');
    is >> movie.year;
    is.ignore();
    is >> movie.likes;
    is.ignore();
    std::getline(is, movie.trailer);
    return is;
}

std::ostream& operator<<(std::ostream& os, const Movie& movie) {
    os << movie.title << "," << movie.genre << "," << movie.year << "," << movie.likes << "," << movie.trailer << "\n";
    return os;
}

