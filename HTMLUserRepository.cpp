#include "HTMLUserRepository.h"
#include <fstream>
#include <Windows.h>

HTMLUserRepository::HTMLUserRepository(const std::string& filename) : UserRepository{ filename } {}

void HTMLUserRepository::saveToFile() const {
    std::ofstream file(filename);
    file << "<!DOCTYPE html>\n<html><head><title>Watchlist</title></head><body>\n";
    file << "<table border=\"1\">\n";
    file << "<tr><td>Title</td><td>Genre</td><td>Year</td><td>Likes</td><td>Trailer</td></tr>\n";
    for (const auto& movie : watchlist) {
        file << "<tr><td>" << movie.getTitle() << "</td><td>" << movie.getGenre() << "</td><td>"
            << movie.getYear() << "</td><td>" << movie.getLikes() << "</td><td><a href=\""
            << movie.getTrailer() << "\">Link</a></td></tr>\n";
    }
    file << "</table>\n</body></html>";
}

void HTMLUserRepository::openInApp() const {
    ShellExecuteA(NULL, "open", filename.c_str(), NULL, NULL, SW_SHOWMAXIMIZED);
}
