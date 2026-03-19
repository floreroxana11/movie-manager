#pragma once
#include "UserRepository.h"

class HTMLUserRepository : public UserRepository {
public:
    HTMLUserRepository(const std::string& filename);

    void saveToFile() const override;
    void openInApp() const override;
    std::vector<Movie>& getAllWatchlist() override {
        return this->watchlist;
    }

};

