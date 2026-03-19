#pragma once
#include "UndoAction.h"
#include "Movie.h"
#include "AdminRepository.h"

class UndoRemove : public UndoAction {
private:
    AdminRepository& repo;
    Movie removedMovie;

public:
    UndoRemove(AdminRepository& repo, const Movie& movie);
    void undo() override;
    void redo() override;
};
