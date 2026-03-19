#pragma once
#include "AdminRepository.h"
#include "UndoAction.h"
#include "Movie.h"

class UndoUpdate : public UndoAction {
private:
    AdminRepository& repo;
    Movie oldMovie;
    Movie newMovie;

public:
    UndoUpdate(AdminRepository& repo, const Movie& oldMovie, const Movie& newMovie);
    void undo() override;
    void redo() override;
};
