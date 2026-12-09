#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

struct FilmData {
    std::string title, director;
    double rating;
    int year, minutes;
};

class Film {
public:
    const FilmData data;
    explicit Film(FilmData details);
    virtual ~Film() = default;
    virtual const char* genre() const = 0;
    static std::unique_ptr<Film> create(const std::string& genre, FilmData data);
};

class Action : public Film {
public:
    using Film::Film;
    const char* genre() const override { return "Action"; }
};
class Comedy : public Film {
public:
    using Film::Film;
    const char* genre() const override { return "Comedy"; }
};
class Drama : public Film {
public:
    using Film::Film;
    const char* genre() const override { return "Drama"; }
};

class Catalog {
    std::vector<std::unique_ptr<Film>> films;
    void requireFilms() const;
    void showFilm(std::size_t index) const;
public:
    void add(const std::string& genre, FilmData data);
    void remove(int number);
    void print() const;
    void sortBy(int criterion);
    void search(bool byDirector, const std::string& text) const;
    void save(const std::string& file) const;
    void load(const std::string& file);
};