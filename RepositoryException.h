#pragma once
#pragma once
#include <string>
#include <exception>

class RepositoryException : public std::exception {
private:
    std::string message;
public:
    explicit RepositoryException(const std::string& msg) : message{ msg } {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

