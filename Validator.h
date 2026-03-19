#pragma once
#include "Movie.h"
#include "ValidationException.h"

class MovieValidator {
public:
    MovieValidator() = default;
    ~MovieValidator() = default;

    void validate(const Movie& movie);
};

