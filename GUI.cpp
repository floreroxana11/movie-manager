#include "GUI.h"
#include "WatchlistTableModel.h"

GUI::GUI(Service& service) : service{ service } {
    initMainGUI();
}

void GUI::initMainGUI() {
    this->setWindowTitle("Movie Manager");
    this->resize(400, 300);

    mainLayout = new QVBoxLayout(this);
    adminModeBtn = new QPushButton("Admin Mode");
    userModeBtn = new QPushButton("User Mode");

    mainLayout->addWidget(new QLabel("Choose Mode:"));
    mainLayout->addWidget(adminModeBtn);
    mainLayout->addWidget(userModeBtn);

    connect(adminModeBtn, &QPushButton::clicked, this, &GUI::showAdminMenu);
    connect(userModeBtn, &QPushButton::clicked, this, &GUI::showUserMenu);
}

void GUI::showAdminMenu() {
    QLayout* currentLayout = this->layout();
    if (currentLayout != nullptr) {
        QLayoutItem* item;
        while ((item = currentLayout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete currentLayout;
    }

    adminWidget = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(adminWidget);

    addBtn = new QPushButton("Add Movie");
    removeBtn = new QPushButton("Remove Movie");
    updateBtn = new QPushButton("Update Movie");
    seeAllBtn = new QPushButton("See All Movies");
    backFromAdminBtn = new QPushButton("Back");
    undoButton = new QPushButton("Undo");
    redoButton = new QPushButton("Redo");

    undoButton->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Z));
    redoButton->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Y));

    layout->addWidget(undoButton);
    layout->addWidget(redoButton);

    layout->addWidget(addBtn);
    layout->addWidget(removeBtn);
    layout->addWidget(updateBtn);
    layout->addWidget(seeAllBtn);
    layout->addWidget(backFromAdminBtn);

    this->setLayout(layout);

    connect(addBtn, &QPushButton::clicked, this, &GUI::addMovieDialog);
    connect(removeBtn, &QPushButton::clicked, this, &GUI::removeMovieDialog);
    connect(updateBtn, &QPushButton::clicked, this, &GUI::updateMovieDialog);
    connect(seeAllBtn, &QPushButton::clicked, this, &GUI::showAllMoviesWindow);
    connect(backFromAdminBtn, &QPushButton::clicked, this, &GUI::backToMain);
    connect(undoButton, &QPushButton::clicked, this, [this]() {
        try {
            service.undo();
            QMessageBox::information(this, "Undo", "Undo performed successfully!");
        }
        catch (const std::exception& e) {
            QMessageBox::warning(this, "Undo Failed", e.what());
        }
        });

    connect(redoButton, &QPushButton::clicked, this, [this]() {
        try {
            service.redo();
            QMessageBox::information(this, "Redo", "Redo performed successfully!");
        }
        catch (const std::exception& e) {
            QMessageBox::warning(this, "Redo Failed", e.what());
        }
        });

}

void GUI::showUserMenu() {
    QLayout* currentLayout = this->layout();
    if (currentLayout != nullptr) {
        QLayoutItem* item;
        while ((item = currentLayout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete currentLayout;
    }

    userWidget = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(userWidget);

    browseBtn = new QPushButton("Browse by Genre");
    deleteBtn = new QPushButton("Delete from Watchlist");
    showBtn = new QPushButton("Show Watchlist");
    openFileBtn = new QPushButton("Open Watchlist File");
    backFromUserBtn = new QPushButton("Back");

    layout->addWidget(browseBtn);
    layout->addWidget(deleteBtn);
    layout->addWidget(showBtn);
    layout->addWidget(openFileBtn);
    layout->addWidget(backFromUserBtn);

    this->setLayout(layout);

    connect(browseBtn, &QPushButton::clicked, this, &GUI::browseByGenreDialog);
    connect(deleteBtn, &QPushButton::clicked, this, &GUI::deleteFromWatchlistDialog);
    connect(showBtn, &QPushButton::clicked, this, &GUI::showWatchlistTable);
    connect(openFileBtn, &QPushButton::clicked, [this]() { service.openWatchlist(); });
    connect(backFromUserBtn, &QPushButton::clicked, this, &GUI::backToMain);
    QPushButton* showTableBtn = new QPushButton("Show Watchlist (Table)");
    layout->addWidget(showTableBtn);
    connect(showTableBtn, &QPushButton::clicked, this, &GUI::showWatchlistTableView);

}

void GUI::backToMain() {
    QLayout* currentLayout = this->layout();
    if (currentLayout != nullptr) {
        QLayoutItem* item;
        while ((item = currentLayout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete currentLayout;
    }
    initMainGUI();
}


void GUI::addMovieDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("Add Movie");
    QFormLayout form(&dialog);

    QLineEdit* titleEdit = new QLineEdit;
    QLineEdit* genreEdit = new QLineEdit;
    QLineEdit* yearEdit = new QLineEdit;
    QLineEdit* likesEdit = new QLineEdit;
    QLineEdit* trailerEdit = new QLineEdit;

    form.addRow("Title:", titleEdit);
    form.addRow("Genre:", genreEdit);
    form.addRow("Year:", yearEdit);
    form.addRow("Likes:", likesEdit);
    form.addRow("Trailer:", trailerEdit);

    QPushButton* addBtn = new QPushButton("Add");
    form.addWidget(addBtn);

    QObject::connect(addBtn, &QPushButton::clicked, [&]() {
        try {
            std::string title = titleEdit->text().toStdString();
            std::string genre = genreEdit->text().toStdString();
            bool ok1, ok2;
            int year = yearEdit->text().toInt(&ok1);
            int likes = likesEdit->text().toInt(&ok2);

            if (!ok1 || !ok2) {
                QMessageBox::critical(&dialog, "Invalid Input", "Year and Likes must be valid integers!");
                return;
            }

            std::string trailer = trailerEdit->text().toStdString();
            service.addMovieAdmin(Movie(title, genre, year, likes, trailer));
            QMessageBox::information(&dialog, "Success", "Movie added successfully!");
            dialog.accept();
        }
        catch (const std::exception& e) {
            QMessageBox::critical(&dialog, "Error", e.what());
        }
        });

    dialog.exec();
}

void GUI::removeMovieDialog() {
    bool ok;
    QString title = QInputDialog::getText(this, "Remove Movie", "Enter title:", QLineEdit::Normal, "", &ok);
    if (ok && !title.isEmpty()) {
        try {
            service.removeMovieAdmin(title.toStdString());
            QMessageBox::information(this, "Success", "Movie removed successfully!");
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Error", e.what());
        }
    }
}

void GUI::updateMovieDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("Update Movie");
    QFormLayout form(&dialog);

    QLineEdit* titleEdit = new QLineEdit;
    QLineEdit* genreEdit = new QLineEdit;
    QLineEdit* yearEdit = new QLineEdit;
    QLineEdit* likesEdit = new QLineEdit;
    QLineEdit* trailerEdit = new QLineEdit;

    form.addRow("Title:", titleEdit);
    form.addRow("Genre:", genreEdit);
    form.addRow("Year:", yearEdit);
    form.addRow("Likes:", likesEdit);
    form.addRow("Trailer:", trailerEdit);

    QPushButton* updateBtn = new QPushButton("Update");
    form.addWidget(updateBtn);

    QObject::connect(updateBtn, &QPushButton::clicked, [&]() {
        try {
            std::string title = titleEdit->text().toStdString();
            std::string genre = genreEdit->text().toStdString();
            int year = yearEdit->text().toInt();
            int likes = likesEdit->text().toInt();
            std::string trailer = trailerEdit->text().toStdString();
            service.updateMovieAdmin(Movie(title, genre, year, likes, trailer));
            QMessageBox::information(&dialog, "Success", "Movie updated successfully!");
            dialog.accept();
        }
        catch (const std::exception& e) {
            QMessageBox::critical(&dialog, "Error", e.what());
        }
        });

    dialog.exec();
}

void GUI::showAllMoviesWindow() {
    QDialog dialog(this);
    dialog.setWindowTitle("All Movies");
    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    QTableWidget* table = new QTableWidget;
    table->setMinimumSize(700, 300);
    auto movies = service.getAllAdminMovies();
    table->setRowCount(static_cast<int>(movies.size()));
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({ "Title", "Genre", "Year", "Likes", "Trailer" });

    for (int i = 0; i < movies.size(); ++i) {
        table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(movies[i].getTitle())));
        table->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(movies[i].getGenre())));
        table->setItem(i, 2, new QTableWidgetItem(QString::number(movies[i].getYear())));
        table->setItem(i, 3, new QTableWidgetItem(QString::number(movies[i].getLikes())));
        table->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(movies[i].getTrailer())));
    }

    layout->addWidget(table);
    dialog.setLayout(layout);
    dialog.exec();
}

void GUI::browseByGenreDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("Browse by Genre");
    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    QLineEdit* genreEdit = new QLineEdit;
    layout->addWidget(new QLabel("Enter genre (empty for all):"));
    layout->addWidget(genreEdit);

    QPushButton* startBtn = new QPushButton("Start Browsing");
    layout->addWidget(startBtn);

    QObject::connect(startBtn, &QPushButton::clicked, [&]() {
        std::string genre = genreEdit->text().toStdString();
        std::vector<Movie> movies = service.getAllAdminMovies();
        std::vector<Movie> filtered;

        if (genre.empty()) filtered = movies;
        else std::copy_if(movies.begin(), movies.end(), std::back_inserter(filtered), [&](const Movie& m) {
            return m.getGenre() == genre;
            });

        if (filtered.empty()) {
            QMessageBox::information(&dialog, "Info", "No movies found for this genre.");
            return;
        }

        int index = 0;
        QDialog browseDialog(this);
        browseDialog.setWindowTitle("Browse Movies");
        QVBoxLayout* bLayout = new QVBoxLayout(&browseDialog);

        QLabel* info = new QLabel;
        QPushButton* openTrailer = new QPushButton("Open Trailer");
        QPushButton* addToWatchlist = new QPushButton("Add to Watchlist");
        QPushButton* nextBtn = new QPushButton("Next");
        QPushButton* closeBtn = new QPushButton("Close");

        std::function<void()> updateDisplay = [&]() {
            const auto& movie = filtered[index];
            info->setText(QString::fromStdString("Title: " + movie.getTitle() + "\nGenre: " + movie.getGenre() +
                "\nYear: " + std::to_string(movie.getYear()) + "\nLikes: " + std::to_string(movie.getLikes())));
            };

        updateDisplay();
        bLayout->addWidget(info);
        bLayout->addWidget(openTrailer);
        bLayout->addWidget(addToWatchlist);
        bLayout->addWidget(nextBtn);
        bLayout->addWidget(closeBtn);

        QObject::connect(openTrailer, &QPushButton::clicked, [&]() {
            QDesktopServices::openUrl(QUrl(QString::fromStdString(filtered[index].getTrailer())));
            });

        QObject::connect(addToWatchlist, &QPushButton::clicked, [&]() {
            try {
                service.addToWatchlist(filtered[index]);
                QMessageBox::information(&browseDialog, "Success", "Movie added to watchlist!");
            }
            catch (const std::exception& e) {
                QMessageBox::warning(&browseDialog, "Warning", e.what());
            }
            });

        QObject::connect(nextBtn, &QPushButton::clicked, [&]() {
            index = (index + 1) % filtered.size();
            updateDisplay();
            });

        QObject::connect(closeBtn, &QPushButton::clicked, [&]() {
            browseDialog.accept();
            dialog.accept(); 
            });

        browseDialog.exec();
        });

    dialog.exec();
}

void GUI::deleteFromWatchlistDialog() {
    bool ok;
    QString title = QInputDialog::getText(this, "Delete from Watchlist", "Enter title:", QLineEdit::Normal, "", &ok);
    if (ok && !title.isEmpty()) {
        try {
            service.removeFromWatchlist(title.toStdString());
            QMessageBox::information(this, "Removed", "Movie removed from watchlist!");

            QMessageBox::StandardButton like = QMessageBox::question(this, "Like", "Do you want to like this movie?", QMessageBox::Yes | QMessageBox::No);
            if (like == QMessageBox::Yes) {
                service.likeMovie(title.toStdString());
                QMessageBox::information(this, "Liked", "Movie liked!");
            }
        }
        catch (const std::exception& e) {
            QMessageBox::critical(this, "Error", e.what());
        }
    }
}

void GUI::showWatchlistTable() {
    QDialog dialog(this);
    dialog.setWindowTitle("Watchlist");
    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    QTableWidget* table = new QTableWidget;
    auto movies = service.getWatchlist();
    table->setRowCount(static_cast<int>(movies.size()));
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({ "Title", "Genre", "Year", "Likes", "Trailer" });

    for (int i = 0; i < movies.size(); ++i) {
        table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(movies[i].getTitle())));
        table->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(movies[i].getGenre())));
        table->setItem(i, 2, new QTableWidgetItem(QString::number(movies[i].getYear())));
        table->setItem(i, 3, new QTableWidgetItem(QString::number(movies[i].getLikes())));
        table->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(movies[i].getTrailer())));
    }

    layout->addWidget(table);
    dialog.setLayout(layout);
    dialog.exec();
}

void GUI::showWatchlistTableView() {
    QDialog dialog(this);
    dialog.setWindowTitle("Watchlist Table View");
    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    QTableView* tableView = new QTableView;

    auto& watchlist = service.getWatchlist(); 
    auto* model = new WatchlistTableModel(watchlist, tableView);
    tableView->setModel(model);

    layout->addWidget(tableView);
    dialog.setLayout(layout);
    dialog.exec();
}

