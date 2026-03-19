#include "Validator.h"

void MovieValidator::validate(const Movie& movie) {
    std::string errors;
    if (movie.getTitle().empty())
        errors += "Title cannot be empty!\n";
    if (movie.getGenre().empty())
        errors += "Genre cannot be empty!\n";
    if (movie.getYear() <= 0)
        errors += "Year must be a positive number!\n";
    if (movie.getLikes() < 0)
        errors += "Likes must be non-negative!\n";
    if (movie.getTrailer().empty())
        errors += "Trailer cannot be empty!\n";

    if (!errors.empty())
        throw ValidationException(errors);
}
