#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include "header.h"
using namespace std;

/* ---------------------------------- 'Series' class ---------------------------------- */
Series::Series() {
    string title = "";
    int year = 0;
    string type = "";
    string country = "";
    int yearWatched = 0;
}

Series::Series(string title, int year, string type, string country, int yearWatched) {
    this->title = title;
    this->year = year;
    this->type = type;
    this->country = country;
    this->yearWatched = yearWatched;
}

// Getters
string Series::getTitle()       { return title;       }
int    Series::getYear()        { return year;        }
string Series::getType()        { return type;        }
string Series::getCountry()     { return country;     }
int    Series::getYearWatched() { return yearWatched; }

// Setters
void Series::setTitle(string title)          { this->title = title;             }
void Series::setYear(int year)               { this->year = year;               }
void Series::setType(string type)            { this->type = type;               }
void Series::setCountry(string country)      { this->country = country;         }
void Series::setYearWatched(int yearWatched) { this->yearWatched = yearWatched; }

bool Series::equals(shared_ptr<Series> other) {
    if (this->title == other->title && this->year == other->year &&
        this->type == other->type && this->country == other->country)
        return true;
    else
        return false;
}

/* --------------------------------- 'Country' class ---------------------------------- */
Country::Country() {
    int num = 0;
    string cnty = "";
    string people = "";
}

Country::Country(int num, string cnty, string people) {
    this->num = num;
    this->cnty = cnty;
    this->people = people;
}

// Getters
int    Country::getNum()    { return num;    }
string Country::getCnty()   { return cnty;   }
string Country::getPeople() { return people; }

// Setters
void Country::setNum(int num)          { this->num = num;       }
void Country::setCnty(string cnty)     { this->cnty = cnty;     }
void Country::setPeople(string people) { this->people = people; }

/* ----------------------------------- 'Book' class ---------------------------------- */
Book::Book() {
    int colId = 0; // Collection unique id
    int colNum = 0;
    string title = "";
}

Book::Book(int colId, int colNum, string title) {
    this->colId = colId;
    this->colNum = colNum;
    this->title = title;
}

// Getters
int    Book::getColId()  { return colId;  }
int    Book::getColNum() { return colNum; }
string Book::getTitle()  { return title;  }

// Setters
void Book::setColId(int colId)    { this->colId = colId;   }
void Book::setColNum(int colNum)  { this->colNum = colNum; }
void Book::setTitle(string title) { this->title = title;   }

/* ----------------------------- 'Book Collection' class ----------------------------- */
BookCol::BookCol() {
    int id = 0;
    string type = "";
    string name = "";
}

BookCol::BookCol(int id, string type, string name) {
    this->id = id;
    this->type = type;
    this->name = name;
}

// Getters
int    BookCol::getId()   { return id;   }
string BookCol::getType() { return type; }
string BookCol::getName() { return name; }

// Setters
void BookCol::setId(int id)        { this->id = id;     }
void BookCol::setType(string type) { this->type = type; }
void BookCol::setName(string name) { this->name = name; }

/* -------------------------------- 'Book Fav' class -------------------------------- */
BookFav::BookFav() {
    string name = "";
}

BookFav::BookFav(string name) {
    this->name = name;
}

// Getters & Setters
string BookFav::getName()            { return name;       }
void   BookFav::setName(string name) { this->name = name; }

/* ----------------------------------- 'Music' class ---------------------------------- */
Music::Music() {
    int id = 0;
    string title = "";
    string artist = "";
    string wav = "";
}

Music::Music(int id, string title, string artist, string wav) {
    this->id = id;
    this->title = title;
    this->artist = artist;
    this->wav = wav;
}

// Getters
int    Music::getId()     { return id;     }
string Music::getTitle()  { return title;  }
string Music::getArtist() { return artist; }
string Music::getWav()    { return wav;    }

// Setters
void Music::setId(int id)            { this->id = id;         }
void Music::setTitle(string title)   { this->title = title;   }
void Music::setArtist(string artist) { this->artist = artist; }
void Music::setWav(string wav)       { this->wav = wav;       }

/* ----------------------------------- 'Playlist' class ------------------------------- */
Playlist::Playlist() {
    int id = 0;
    string name = "";
}

Playlist::Playlist(int id, string name) {
    this->id = id;
    this->name = name;
}

// Getters
int    Playlist::getId()   { return id;   }
string Playlist::getName() { return name; }

// Setters
void Playlist::setId(int id)        { this->id = id;     }
void Playlist::setName(string name) { this->name = name; }
