#pragma once
#include <QAbstractTableModel>
#include "Movie.h"
#include <vector>

class WatchlistTableModel : public QAbstractTableModel {
    Q_OBJECT

private:
    std::vector<Movie>& watchlist;

public:
    explicit WatchlistTableModel(std::vector<Movie>& watchlist, QObject* parent = nullptr)
        : QAbstractTableModel(parent), watchlist(watchlist) {
    }

    int rowCount(const QModelIndex& parent = QModelIndex()) const override {
        return static_cast<int>(watchlist.size());
    }

    int columnCount(const QModelIndex& parent = QModelIndex()) const override {
        return 5;  //title, genre, year, likes, trailer
    }

    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override {
        if (role == Qt::DisplayRole) {
            const Movie& movie = watchlist[index.row()];
            switch (index.column()) {
            case 0: return QString::fromStdString(movie.getTitle());
            case 1: return QString::fromStdString(movie.getGenre());
            case 2: return movie.getYear();
            case 3: return movie.getLikes();
            case 4: return QString::fromStdString(movie.getTrailer());
            default: return QVariant();
            }
        }
        return QVariant();
    }

    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override {
        if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
            switch (section) {
            case 0: return "Title";
            case 1: return "Genre";
            case 2: return "Year";
            case 3: return "Likes";
            case 4: return "Trailer";
            }
        }
        return QVariant();
    }

    void refresh() {
        beginResetModel();
        endResetModel();
    }

};
