#pragma once

#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QLabel>
#include <QDialog>
#include <QInputDialog>
#include <QComboBox>
#include <QDesktopServices>
#include <QUrl>
#include "Service.h"

class GUI : public QWidget {
    Q_OBJECT

private:
    Service& service;


    // Main window buttons
    QPushButton* adminModeBtn;
    QPushButton* userModeBtn;

    // Layouts
    QVBoxLayout* mainLayout;

    // Admin mode widgets
    QWidget* adminWidget;
    QPushButton* addBtn;
    QPushButton* removeBtn;
    QPushButton* updateBtn;
    QPushButton* seeAllBtn;
    QPushButton* backFromAdminBtn;

    // User mode widgets
    QWidget* userWidget;
    QPushButton* browseBtn;
    QPushButton* deleteBtn;
    QPushButton* showBtn;
    QPushButton* openFileBtn;
    QPushButton* backFromUserBtn;

    QPushButton* undoButton;
    QPushButton* redoButton;


    void initMainGUI();
    void showAdminMenu();
    void showUserMenu();
    void backToMain();

    // Admin functions
    void addMovieDialog();
    void removeMovieDialog();
    void updateMovieDialog();
    void showAllMoviesWindow();

    // User functions
    void browseByGenreDialog();
    void deleteFromWatchlistDialog();
    void showWatchlistTable();

    void showWatchlistTableView();


public:
    GUI(Service& service);
};
