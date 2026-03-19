#include "AdminRepository.h"
#include <fstream>
#include <algorithm>

AdminRepository::AdminRepository(const std::string& filename) : filename{ filename } {
    loadFromFile();
}

void AdminRepository::loadFromFile() {
    std::ifstream file(filename);
    if (!file.is_open())
        return;

    Movie movie;
    while (file >> movie) {
        movies.push_back(movie);
    }
    file.close();
}

void AdminRepository::writeToFile() {
    std::ofstream file(filename);
    for (const auto& movie : movies)
        file << movie;
    file.close();
}

void AdminRepository::addMovie(const Movie& movie) {
    auto it = std::find(movies.begin(), movies.end(), movie);
    if (it != movies.end())
        throw RepositoryException("Movie already exists!");

    movies.push_back(movie);
    writeToFile();
}

void AdminRepository::removeMovie(const std::string& title) {
    auto it = std::find_if(movies.begin(), movies.end(), [&title](const Movie& m) {
        return m.getTitle() == title;
        });

    if (it == movies.end())
        throw RepositoryException("Movie does not exist!");

    movies.erase(it);
    writeToFile();
}

void AdminRepository::updateMovie(const Movie& movie) {
    auto it = std::find(movies.begin(), movies.end(), movie);
    if (it == movies.end())
        throw RepositoryException("Movie does not exist!");

    *it = movie;
    writeToFile();
}

std::vector<Movie> AdminRepository::getAllMovies() const {
    return movies;
}

int AdminRepository::getSize() const {
    return static_cast<int>(movies.size());
}

Movie AdminRepository::findByTitle(const std::string& title) const {
    for (const auto& m : movies)
        if (m.getTitle() == title)
            return m;
    throw RepositoryException("Movie not found!");
}
