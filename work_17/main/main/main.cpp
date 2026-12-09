#include "Catalog.h"
#include "Console.h"
#include <limits>
#include <utility>

using namespace std;

void addFilm(Catalog& catalog) {
    int kind = readNumber("Genre: 1 Action, 2 Comedy, 3 Drama: ", 1, 3);
    const char* genres[] = {"Action", "Comedy", "Drama"};
    FilmData film;
    film.title = readText("Title: ");
    film.director = readText("Director: ");
    film.rating = readNumber("Rating (0-10): ", 0.0, 10.0);
    film.year = readNumber("Year: ", 1, 9999);
    film.minutes = readNumber("Duration in minutes: ", 1, numeric_limits<int>::max());
    catalog.add(genres[kind - 1], std::move(film));
    cout << "Film added\n";
}

void saveCatalog(const Catalog& catalog) {
    for (;;) {
        string name = readText("File name (or - to cancel): ");
        if (name == "-") return;
        try {
            catalog.save(name);
            cout << "Saved\n";
            return;
        } catch (const runtime_error& error) {
            cout << error.what() << ". Choose another name.\n";
        }
    }
}

int main() {
    Catalog catalog;
    for (;;) {
        try {
            cout << "\n1 Add  2 List  3 Sort  4 Search  5 Remove  6 Save  7 Load  0 Exit\n";
            int choice = readNumber("Choice: ", 0, 7);
            if (choice == 0) return 0;
            if (choice == 1) addFilm(catalog);
            else if (choice == 2) catalog.print();
            else if (choice == 3) {
                catalog.sortBy(readNumber("Sort: 1 Rating (high first), 2 Year, 3 Duration: ", 1, 3));
                catalog.print();
            } else if (choice == 4) {
                int field = readNumber("Search: 1 Title, 2 Director: ", 1, 2);
                catalog.search(field == 2, readText("Text (case-sensitive): "));
            } else if (choice == 5) {
                catalog.remove(readNumber("Film number: ", 1, numeric_limits<int>::max()));
                cout << "Film removed\n";
            } else if (choice == 6) saveCatalog(catalog);
            else {
                catalog.load(readText("File: "));
                cout << "Loaded\n";
            }
        } catch (const exception& error) {
            if (!cin) return 0;
            cout << "Error: " << error.what() << '\n';
        }
    }
}