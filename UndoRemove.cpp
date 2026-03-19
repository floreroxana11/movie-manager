#include "UndoRemove.h"

UndoRemove::UndoRemove(AdminRepository& repo, const Movie& movie)
    : repo(repo), removedMovie(movie) {
}

void UndoRemove::undo() {
    repo.addMovie(removedMovie);
}

void UndoRemove::redo() {
    repo.removeMovie(removedMovie.getTitle());
}
