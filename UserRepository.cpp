#include "UserRepository.h"

UserRepository::UserRepository(const std::string& filename) : filename{ filename } {}


void UserRepository::addMovieToWatchlist(const Movie& movie) {
    auto it = std::find_if(watchlist.begin(), watchlist.end(), [&](const Movie& m) {
        return m.getTitle() == movie.getTitle();
        });

    if (it != watchlist.end())
        throw std::runtime_error("Movie already in watchlist!");

    watchlist.push_back(movie);
}


void UserRepository::removeMovieFromWatchlist(const std::string& title) {
    auto it = std::find_if(watchlist.begin(), watchlist.end(), [&](const Movie& m) {
        return m.getTitle() == title;
        });
    if (it != watchlist.end()) {
        watchlist.erase(it);
    }
}


std::vector<Movie>& UserRepository::getAllWatchlist() {
    return watchlist;
}
