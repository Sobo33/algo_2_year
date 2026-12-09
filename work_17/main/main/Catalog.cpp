#include "Catalog.h"
#include "TextFile.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <utility>

using namespace std;

Film::Film(FilmData details) : data(std::move(details)) {
    if (data.title.find_first_not_of(" \t") == string::npos || data.director.find_first_not_of(" \t") == string::npos)
        throw invalid_argument("Title and director are required");
    if (!isfinite(data.rating) || data.rating < 0 || data.rating > 10 ||
        data.year < 1 || data.year > 9999 || data.minutes <= 0)
        throw out_of_range("Invalid rating, year or duration");
}

unique_ptr<Film> Film::create(const string& genre, FilmData data) {
    if (genre == "Action") return make_unique<Action>(std::move(data));
    if (genre == "Comedy") return make_unique<Comedy>(std::move(data));
    if (genre == "Drama") return make_unique<Drama>(std::move(data));
    throw invalid_argument("Unknown genre");
}

void Catalog::add(const string& genre, FilmData data) {
    films.push_back(Film::create(genre, std::move(data)));
}

void Catalog::requireFilms() const {
    if (films.empty()) throw logic_error("Catalog is empty");
}

void Catalog::remove(int number) {
    requireFilms();
    if (number < 1 || static_cast<size_t>(number) > films.size()) throw out_of_range("No film with that number");
    films.erase(films.begin() + (number - 1));
}

void Catalog::showFilm(size_t i) const {
    const auto& f = films[i];
    const auto& d = f->data;
    cout << i + 1 << " | " << f->genre() << " | " << d.title << " | " << d.director
         << " | rating " << d.rating << " | " << d.year << " | " << d.minutes << " min\n";
}

void Catalog::print() const {
    requireFilms();
    for (size_t i = 0; i < films.size(); ++i) showFilm(i);
}

void Catalog::sortBy(int criterion) {
    requireFilms();
    if (criterion < 1 || criterion > 3) throw invalid_argument("Unknown sort order");
    stable_sort(films.begin(), films.end(), [criterion](const auto& a, const auto& b) {
        if (criterion == 1) return a->data.rating > b->data.rating;
        if (criterion == 2) return a->data.year < b->data.year;
        return a->data.minutes < b->data.minutes;
    });
}

void Catalog::search(bool byDirector, const string& text) const {
    requireFilms();
    bool found = false;
    for (size_t i = 0; i < films.size(); ++i) {
        const string& field = byDirector ? films[i]->data.director : films[i]->data.title;
        if (field.find(text) != string::npos) {
            showFilm(i);
            found = true;
        }
    }
    if (!found) cout << "No matches\n";
}

void Catalog::save(const string& file) const {
    ostringstream out;
    out << "MOVIES1 " << films.size() << '\n' << setprecision(numeric_limits<double>::max_digits10);
    for (const auto& f : films) {
        const auto& d = f->data;
        out << f->genre() << ' ' << quoted(d.title) << ' ' << quoted(d.director) << ' '
            << d.rating << ' ' << d.year << ' ' << d.minutes << '\n';
    }
    saveText(file, out.str());
}

void Catalog::load(const string& file) {
    ifstream input(file);
    if (!input) throw runtime_error("Cannot open movie file");
    istringstream header(nextLine(input));
    string format; int count;
    if (!(header >> format >> count) || format != "MOVIES1" || count < 0) throw runtime_error("Invalid movie header");
    endOfRecord(header);
    Catalog loaded;
    for (int i = 0; i < count; ++i) {
        istringstream row(nextLine(input));
        string genre; FilmData film{};
        row >> genre >> quoted(film.title) >> quoted(film.director) >> film.rating >> film.year >> film.minutes;
        endOfRecord(row);
        loaded.add(genre, std::move(film));
    }
    input >> ws;
    if (input.bad() || !input.eof()) throw runtime_error("Unexpected movie data");
    films.swap(loaded.films);
}