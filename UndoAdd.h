#pragma once
#include "UndoAction.h"
#include "Movie.h"
#include "AdminRepository.h"

class UndoAdd : public UndoAction {
private:
    AdminRepository& repo;
    Movie addedMovie;

public:
    UndoAdd(AdminRepository& repo, const Movie& movie);
    void undo() override;
    void redo() override;
};
