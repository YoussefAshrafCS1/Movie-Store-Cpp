# Movie Store Management System (C++)

A console application for a small movie-rental store, written in C++ for a university programming course. It manages the movie catalogue and customers, handles rentals and returns, tracks ratings, and saves everything to text files so data survives between runs.

![C++](https://img.shields.io/badge/C%2B%2B-00599C?logo=cplusplus&logoColor=white)

## Features

- **Catalogue and customers**: add and list movies (with rental and overdue fees) and customers
- **Rentals**: rent a movie with a due date, return it, and list everything currently rented
- **Overdue report**: enter today's date to see every customer holding an overdue movie
- **Ratings**: rate movies and list them with their average rating
- **Reports**: most-rented movies and top customers
- **Persistence**: data is written to and loaded from `movies.txt` and `customers.txt` with file streams

## Implementation

- Plain C++ with `struct`s for `date`, `movie` and `customer`, held in fixed-size arrays
- `<fstream>` for saving and loading data at startup and exit
- A menu loop that dispatches to one function per feature

## Build and run

```bash
g++ -std=c++17 -o movie_store movie_store.cpp
./movie_store
```

On Windows with MinGW: `g++ -o movie_store.exe movie_store.cpp`, then run `movie_store.exe`. The two data files are created automatically on first save.
