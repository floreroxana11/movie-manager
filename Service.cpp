#include "Service.h"
#include "UndoAdd.h"
#include "UndoRemove.h"
#include "UndoUpdate.h"
#include <stdexcept>

Service::Service(AdminRepository& adminRepo, std::unique_ptr<UserRepository> userRepo)
    : adminRepo(adminRepo), userRepo(std::move(userRepo)) {
}

void Service::addMovieAdmin(const Movie& movie) {
    validator.validate(movie);
    adminRepo.addMovie(movie);
    undoActions.push(std::make_unique<UndoAdd>(adminRepo, movie));
    while (!redoActions.empty()) redoActions.pop();
}

void Service::removeMovieAdmin(const std::string& title) {
    Movie movie = adminRepo.findByTitle(title);
    adminRepo.removeMovie(title);
    undoActions.push(std::make_unique<UndoRemove>(adminRepo, movie));
    while (!redoActions.empty()) redoActions.pop();
}

void Service::updateMovieAdmin(const Movie& movie) {
    validator.validate(movie);
    Movie oldMovie = adminRepo.findByTitle(movie.getTitle());
    adminRepo.updateMovie(movie);
    undoActions.push(std::make_unique<UndoUpdate>(adminRepo, oldMovie, movie));
    while (!redoActions.empty()) redoActions.pop();
}

std::vector<Movie> Service::getAllAdminMovies() const {
    return adminRepo.getAllMovies();
}

void Service::addToWatchlist(const Movie& movie) {
    userRepo->addMovieToWatchlist(movie);
}

void Service::saveWatchlistToFile() const {
    userRepo->saveToFile();
}

void Service::openWatchlist() const {
    userRepo->openInApp();
}

std::vector<Movie>& Service::getWatchlist() {
    return userRepo->getAllWatchlist();  
}


void Service::removeFromWatchlist(const std::string& title) {
    userRepo->removeMovieFromWatchlist(title);
}

void Service::likeMovie(const std::string& title) {
    Movie movie = adminRepo.findByTitle(title);
    Movie liked{ movie.getTitle(), movie.getGenre(), movie.getYear(), movie.getLikes() + 1, movie.getTrailer() };
    adminRepo.updateMovie(liked);
}

void Service::undo() {
    if (undoActions.empty()) throw std::runtime_error("No more undos!");
    auto action = std::move(undoActions.top());
    undoActions.pop();
    action->undo();
    redoActions.push(std::move(action));
}

void Service::redo() {
    if (redoActions.empty()) throw std::runtime_error("No more redos!");
    auto action = std::move(redoActions.top());
    redoActions.pop();
    action->redo();
    undoActions.push(std::move(action));
}
