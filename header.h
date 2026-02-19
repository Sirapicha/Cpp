#pragma once
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// main.cpp
void mainProgram();
void mainSeries();
void mainBooks();
void mainPlaylists();

// classes.cpp
class Series {
    private:
        string title, type, country;
        int year, yearWatched;

    public:
        Series();
        Series(string title, int year, string type, string country, int yearWatched);

        string getTitle();
        int    getYear();
        string getType();
        string getCountry();
        int    getYearWatched();

        void setTitle(string title);
        void setYear(int year);
        void setType(string type);
        void setCountry(string country);
        void setYearWatched(int yearWatched);

        bool equals(shared_ptr<Series> other);
};

class Country {
    private:
        int num;
        string cnty, people;

    public:
        Country();
        Country(int num, string cnty, string people);

        int    getNum();
        string getCnty();
        string getPeople();

        void setNum(int num);
        void setCnty(string cnty);
        void setPeople(string people);
};

class Book {
    private:
        int colId, colNum;
        string title;

    public:
        Book();
        Book(int colId, int colNum, string title);

        int    getColId();
        int    getColNum();
        string getTitle();

        void setColId(int colId);
        void setColNum(int colNum);
        void setTitle(string title);
};

class BookCol {
    private:
        int id;
        string type, name;

    public:
        BookCol();
        BookCol(int id, string type, string name);

        int    getId();
        string getType();
        string getName();

        void setId(int id);
        void setType(string type);
        void setName(string name);
};

class BookFav {
    private:
        string name;

    public:
        BookFav();
        BookFav(string name);

        string getName();
        void setName(string name);
};

class Music {
    private:
        int id;
        string title, artist, wav;

    public:
        Music();
        Music(int id, string title, string artist, string wav);

        int    getId();
        string getTitle();
        string getArtist();
        string getWav();

        void setId(int id);
        void setTitle(string title);
        void setArtist(string artist);
        void setWav(string wav);
};

class Playlist {
    private:
        int id;
        string name;

    public:
        Playlist();
        Playlist(int id, string name);

        int getId();
        string getName();

        void setId(int id);
        void setName(string pl);
};

// series.cpp
void viewAllList(vector<shared_ptr<Series>> &seriesVector);
void search(vector<shared_ptr<Series>> &seriesVector, vector<shared_ptr<Country>> &countryVector, int currentYear);
void searchTitle(vector<shared_ptr<Series>> &seriesVector, vector<shared_ptr<Country>> &countryVector, int currentYear);
void edit(vector<shared_ptr<Series>> &seriesVector, vector<shared_ptr<Country>> &countryVector, int currentYear, int index);
void searchYearReleased(vector<shared_ptr<Series>> &seriesVector);
void searchYearWatched(vector<shared_ptr<Series>> &seriesVector);
void searchCountryType(vector<shared_ptr<Series>> &seriesVector, vector<shared_ptr<Country>> &countryVector);
void add(vector<shared_ptr<Series>> &seriesVector, vector<shared_ptr<Country>> &countryVector, int currentYear);
void remove(vector<shared_ptr<Series>> &seriesVector, int currentYear);

// helpFunc.cpp
void printLine();
void quit(string c);
void centering(string inStr);
void centering(string inStr, int scrnLen);
string spacing(string str);
string allLowCap(string str);
string firstUpCap(string str);
bool checkNumber(string str);
bool checkWavInput(string &filename, int size);

void fillSeriesVector(vector<shared_ptr<Series>> &seriesVector, string filename);
void fillCountryVector(vector<shared_ptr<Country>> &countryVector, string filename);

void fillBookVector(vector<shared_ptr<Book>> &bookVector, string filename);
void fillBookColVector(vector<shared_ptr<BookCol>> &bookColVector, string filename);
void fillBookFavVector(vector<shared_ptr<BookFav>> &bookFavVector, string filename);

void fillMusicVector(vector<shared_ptr<Music>> &musicVector, string filename);
void fillPlaylistVector(vector<shared_ptr<Playlist>> &playlistVector, string filename);

void clearTextFile(); //(?)
void writeNewTextFile(vector<shared_ptr<Series>> &seriesVector, int currentYear);
void writeInTextFile(vector<shared_ptr<Series>> &seriesVector, string filename, int yearWatched);

void writeInBookFile(vector<shared_ptr<Book>> &bookVector);
void writeInBookColFile(vector<shared_ptr<BookCol>> &bookColVector);
void writeInBookFavFile(vector<shared_ptr<BookFav>> &bookFavVector);

void writeInPlaylistFile(vector<shared_ptr<Playlist>> &playlistVector);
void writeInSongFile(vector<shared_ptr<Music>> &musicVector);

void sortByTitle(vector<shared_ptr<Series>> &seriesVector);
void sortByYear(vector<shared_ptr<Series>> &seriesVector);
void sortByYearWatched(vector<shared_ptr<Series>> &seriesVector);

void sortBookColNum(vector<shared_ptr<Book>> &bookVector);

int binarySearchTitle(vector<shared_ptr<Series>> &seriesVector, string title);
int binarySearchYear(vector<shared_ptr<Series>> &seriesVector, int year);
int binarySearchYearWatched(vector<shared_ptr<Series>> &seriesVector, int yearWatched);

bool checkDuplicates(shared_ptr<Series> vector1, shared_ptr<Series> vector2);
void removeDuplicates(vector<shared_ptr<Series>> &seriesVector, int currentYear);

void choicePlaylist(string c, vector<shared_ptr<Music>> &musicVector, vector<shared_ptr<Playlist>> &playlistVector, int total);
void choiceBook(string c, vector<shared_ptr<Book>> &bookVector, vector<shared_ptr<BookCol>> &bookColVector, vector<shared_ptr<BookFav>> &bookFavVector, int total);

// playlists.cpp
void displayPlaylist(vector<shared_ptr<Music>> &musicVector, vector<shared_ptr<Playlist>> &playlistVector, string name, int id);
void deletePlaylist(vector<shared_ptr<Music>> &musicVector, vector<shared_ptr<Playlist>> &playlistVector, string name, int id);
void deleteSong(vector<shared_ptr<Music>> &musicVector, vector<shared_ptr<Playlist>> &playlistVector, string name, int id);

void newSong(vector<shared_ptr<Music>> &musicVector, vector<shared_ptr<Playlist>> &playlistVector);
void newPlaylist(vector<shared_ptr<Playlist>> &playlistVector);
void renamePlaylist(vector<shared_ptr<Playlist>> &playlistVector, string name);

// books.cpp
void addBook(vector<shared_ptr<Book>> &bookVector, vector<shared_ptr<BookCol>> &bookColVector);
void removeBook(vector<shared_ptr<Book>> &bookVector, vector<shared_ptr<BookCol>> &bookColVector);

void addCollection(vector<shared_ptr<Book>> &bookVector, vector<shared_ptr<BookCol>> &bookColVector);
void removeCollection(vector<shared_ptr<Book>> &bookVector, vector<shared_ptr<BookCol>> &bookColVector);
void displaySpecificCollection(vector<shared_ptr<Book>> &bookVector, vector<shared_ptr<BookCol>> &bookColVector, int index);

void viewFavs(vector<shared_ptr<BookFav>> &bookFavVector);
