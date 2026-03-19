#include <QApplication>
#include <QMessageBox>
#include "gui.h"
#include "CSVUserRepository.h"
#include "HTMLUserRepository.h"
#include "AdminRepository.h"
#include "Service.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QMessageBox msgBox;
    msgBox.setWindowTitle("Select Watchlist Format");
    msgBox.setText("Choose the format for your watchlist:");
    QPushButton* csvBtn = msgBox.addButton("CSV", QMessageBox::AcceptRole);
    QPushButton* htmlBtn = msgBox.addButton("HTML", QMessageBox::AcceptRole);
    msgBox.exec();

    std::unique_ptr<UserRepository> userRepo;
    if (msgBox.clickedButton() == htmlBtn)
        userRepo = std::make_unique<HTMLUserRepository>("watchlist.html");
    else
        userRepo = std::make_unique<CSVUserRepository>("watchlist.csv");

    AdminRepository adminRepo("admin.txt");
    Service service(adminRepo, std::move(userRepo));
    GUI gui(service);
    gui.show();

    return app.exec();
}
