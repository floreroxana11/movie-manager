#pragma once
#include "AdminRepository.h"
#include "UserRepository.h"
#include "Validator.h"
#include "UndoAction.h"
#include "UndoAdd.h"
#include "UndoRemove.h"
#include "UndoUpdate.h"
#include <memory>
#include <stack>

class Service {
private:
    AdminRepository& adminRepo;
    std::unique_ptr<UserRepository> userRepo;
    MovieValidator validator;

    std::stack<std::unique_ptr<UndoAction>> undoActions;
    std::stack<std::unique_ptr<UndoAction>> redoActions;

public:
    Service(AdminRepository& adminRepo, std::unique_ptr<UserRepository> userRepo);

    // Admin operations
    void addMovieAdmin(const Movie& movie);
    void removeMovieAdmin(const std::string& title);
    void updateMovieAdmin(const Movie& movie);
    std::vector<Movie> getAllAdminMovies() const;

    // User operations
    void addToWatchlist(const Movie& movie);
    void saveWatchlistToFile() const;
    void openWatchlist() const;
    std::vector<Movie>& getWatchlist();
    void removeFromWatchlist(const std::string& title);
    void likeMovie(const std::string& title);

    // Undo/Redo
    void undo();
    void redo();
};
