#pragma once
#include "UserRepository.h"

class CSVUserRepository : public UserRepository {
public:
    CSVUserRepository(const std::string& filename);

    void saveToFile() const override;
    void openInApp() const override;
    std::vector<Movie>& getAllWatchlist() override {
        return this->watchlist;
    }


};

