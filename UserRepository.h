#pragma once
#include "Movie.h"
#include <vector>
#include <string>

class UserRepository {
protected:
    std::vector<Movie> watchlist;
    std::string filename;

public:
    UserRepository(const std::string& filename);
    virtual ~UserRepository() = default;

    virtual void addMovieToWatchlist(const Movie& movie);
    virtual void saveToFile() const = 0;
    virtual void openInApp() const = 0;
    virtual void removeMovieFromWatchlist(const std::string& title);
    virtual std::vector<Movie>& getAllWatchlist() = 0;
};
