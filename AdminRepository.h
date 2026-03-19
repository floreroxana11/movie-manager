#pragma once
#include "Movie.h"
#include "RepositoryException.h"
#include <vector>
#include <string>

class AdminRepository {
private:
    std::vector<Movie> movies;
    std::string filename;

    void loadFromFile();
    void writeToFile();
public:
    AdminRepository(const std::string& filename);

    void addMovie(const Movie& movie);
    void removeMovie(const std::string& title);
    void updateMovie(const Movie& movie);
    std::vector<Movie> getAllMovies() const;
    int getSize() const;
    Movie findByTitle(const std::string& title) const;

};