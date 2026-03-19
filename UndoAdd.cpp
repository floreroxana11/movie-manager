#include "UndoAdd.h"

UndoAdd::UndoAdd(AdminRepository& repo, const Movie& movie)
    : repo(repo), addedMovie(movie) {
}

void UndoAdd::undo() {
    repo.removeMovie(addedMovie.getTitle());
}

void UndoAdd::redo() {
    repo.addMovie(addedMovie);
}
