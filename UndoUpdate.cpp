#include "UndoUpdate.h"

UndoUpdate::UndoUpdate(AdminRepository& repo, const Movie& oldM, const Movie& newM)
    : repo(repo), oldMovie(oldM), newMovie(newM) {
}

void UndoUpdate::undo() {
    repo.updateMovie(oldMovie);
}

void UndoUpdate::redo() {
    repo.updateMovie(newMovie);
}
