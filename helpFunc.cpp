#include <algorithm>
#include <bits/stdc++.h>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include "header.h"
using namespace std;

void printLine() {
    cout << " _______________________________________________________\n";
}

void quit(string c) {
    if (c == "Q" || c == "q") {
        cout << "\n";
        centering("Good Bye!");
        cout << "\n _______________________________________________________\n\n";
        exit(0);
    }
}

void centering(string inStr) {
    int const screenLen = 55;
    int inLen = inStr.size();

    int pad_left = (screenLen - inLen) / 2;
    //int pad_right = screenLen - pad_left - inLen;

    string outStr = " " + string(pad_left, ' ') + inStr;
    cout << outStr;
}

void centering(string inStr, int scrnLen) {
    int const screenLen = scrnLen;
    int inLen = inStr.size();

    int pad_left = (screenLen - inLen) / 2;
    //int pad_right = screenLen - pad_left - inLen;

    string outStr = " " + string(pad_left, ' ') + inStr;
    cout << outStr;
}

string spacing(string str) {
    string spacedString;
    for (auto itr : str) {
        spacedString += itr;
        spacedString += ' ';
    }
    return spacedString;
}

string allLowCap(string str) {
    for (size_t i = 0; i < str.length(); ++i) {
        str[i] = tolower(str[i]);
    }
    return str;
}

string firstUpCap(string str) {
    str[0] = toupper(str[0]);
    for (size_t i = 1; i < str.length(); ++i) {
        str[i] = tolower(str[i]);
    }
    return str;
}

bool checkNumber(string str) {
    // Check if input is number or string
    for (int i = 0; i < str.length(); i++)
        if (isdigit(str[i]) == false)
            return false;
    return true;
}

bool checkWavInput(string &filename, int size) {
    int count = 0;
    for (int i = size; i > size-3; i--) {
        if (filename[i]   == 'v') { count++; }
        if (filename[i-1] == 'a') { count++; }
        if (filename[i-2] == 'w') { count++; }
        if (filename[i-3] == '.') { count++; }
    }
    if (count == 4) {
        return true;
    }
    return false;
}

void fillSeriesVector(vector<shared_ptr<Series>> &seriesVector, string filename) {
    ifstream infile;
    infile.open(filename.c_str());

    if (!infile.is_open()) {
        cout << "\n"; centering("File Not Found"); cout << "\n"; printLine(); cout << "\n\n";
        exit(0);
    }

    string title, type, country;
    int year, yearWatched;
    string line, myString;

    while (getline(infile, line)) {
        stringstream ss(line);
        getline(ss, title, '/');
        getline(ss, myString, '/');
        year = atoi(myString.c_str());
        getline(ss, type, '/');
        getline(ss, country, '/');
        getline(ss, myString, '/');
        yearWatched = atoi(myString.c_str());

        shared_ptr<Series> temp = make_shared<Series>(title, year, type, country, yearWatched);
        seriesVector.push_back(temp);
    }
    infile.close();
}

void fillCountryVector(vector<shared_ptr<Country>> &countryVector, string filename) {
    ifstream infile;
    infile.open(filename.c_str());

    if (!infile.is_open()) {
        cout << "\n"; centering("File Not Found"); cout << "\n"; printLine(); cout << "\n\n";
        exit(0);
    }

    int num;
    string cnty, people;
    string line, myString;

    while (getline(infile, line)) {
        stringstream ss(line);
        getline(ss, myString, '/');
        num = atoi(myString.c_str());
        getline(ss, cnty, '/');
        getline(ss, people, '/');

        shared_ptr<Country> temp = make_shared<Country>(num, cnty, people);
        countryVector.push_back(temp);
    }
    infile.close();
}

void fillBookVector(vector<shared_ptr<Book>> &bookVector, string filename) {
    ifstream infile;
    infile.open(filename.c_str());

    if (!infile.is_open()) {
        cout << "\n"; centering("File Not Found"); cout << "\n"; printLine(); cout << "\n\n";
        exit(0);
    }

    int colId, colNum;
    string title, line, myString;

    while (getline(infile, line)) {
        stringstream ss(line);
        getline(ss, myString, '/');
        colId = atoi(myString.c_str());
        getline(ss, myString, '/');
        colNum = atoi(myString.c_str());
        getline(ss, title, '/');

        shared_ptr<Book> temp = make_shared<Book>(colId, colNum, title);
        bookVector.push_back(temp);
    }
    infile.close();
}

void fillBookColVector(vector<shared_ptr<BookCol>> &bookColVector, string filename) {
    ifstream infile;
    infile.open(filename.c_str());

    if (!infile.is_open()) {
        cout << "\n"; centering("File Not Found"); cout << "\n"; printLine(); cout << "\n\n";
        exit(0);
    }

    int id;
    string type, name;
    string line, myString;

    while (getline(infile, line)) {
        stringstream ss(line);
        getline(ss, myString, '/');
        id = atoi(myString.c_str());
        getline(ss, type, '/');
        getline(ss, name, '/');

        shared_ptr<BookCol> temp = make_shared<BookCol>(id, type, name);
        bookColVector.push_back(temp);
    }
    infile.close();
}

void fillBookFavVector(vector<shared_ptr<BookFav>> &bookFavVector, string filename) {
    ifstream infile;
    infile.open(filename.c_str());

    if (!infile.is_open()) {
        cout << "\n"; centering("File Not Found"); cout << "\n"; printLine(); cout << "\n\n";
        exit(0);
    }

    string name, line, myString;

    while (getline(infile, line)) {
        stringstream ss(line);
        getline(ss, name, '/');

        shared_ptr<BookFav> temp = make_shared<BookFav>(name);
        bookFavVector.push_back(temp);
    }
    infile.close();
}

void fillMusicVector(vector<shared_ptr<Music>> &musicVector, string filename) {
    ifstream infile;
    infile.open(filename.c_str());

    if (!infile.is_open()) {
        cout << "\n"; centering("File Not Found"); cout << "\n"; printLine(); cout << "\n\n";
        exit(0);
    }

    int id;
    string title, artist, wav;
    string line, myString;

    while (getline(infile, line)) {
        stringstream ss(line);
        getline(ss, myString, '/');
        id = atoi(myString.c_str());
        getline(ss, title, '/');
        getline(ss, artist, '/');
        getline(ss, wav, '/');

        shared_ptr<Music> temp = make_shared<Music>(id, title, artist, wav);
        musicVector.push_back(temp);
    }
    infile.close();
}

void fillPlaylistVector(vector<shared_ptr<Playlist>> &playlistVector, string filename) {
    ifstream infile;
    infile.open(filename.c_str());

    if (!infile.is_open()) {
        cout << "\n"; centering("File Not Found"); cout << "\n"; printLine(); cout << "\n\n";
        exit(0);
    }

    int id;
    string name;
    string line, myString;

    while (getline(infile, line)) {
        stringstream ss(line);
        getline(ss, myString, '/');
        id = atoi(myString.c_str());
        getline(ss, name, '/');

        shared_ptr<Playlist> temp = make_shared<Playlist>(id, name);
        playlistVector.push_back(temp);
    }
    infile.close();
}

void clearTextFile() {
    ofstream ofs;
    ofs.open("All_list.txt", ofstream::out | ofstream::trunc);
    ofs.close();
}

void writeNewTextFile(vector<shared_ptr<Series>> &seriesVector, int currentYear) {
    string line;
    ifstream infile;
    infile.open("All_list.txt");
    ofstream temp;
    temp.open("temp.txt");

    for (int i = 0; i < seriesVector.size(); i++) {
        temp << seriesVector[i]->getTitle() << "/" << seriesVector[i]->getYear() << "/" << seriesVector[i]->getType() << "/"
             << seriesVector[i]->getCountry() << "/" << seriesVector[i]->getYearWatched() << "/" << endl;
    }

    infile.close();
    temp.close();
    remove("All_list.txt");
    rename("temp.txt", "All_list.txt");

    for (int i = 2020; i < currentYear + 1; i++) {
        string str = to_string(currentYear) + "_list.txt";
        writeInTextFile(seriesVector, str, i);
    }
}

void writeInTextFile(vector<shared_ptr<Series>> &seriesVector, string filename, int yearWatched) {
    string line;
    ifstream infile;
    infile.open(filename.c_str());
    ofstream temp;
    temp.open("temp.txt");

    for (int i = 0; i < seriesVector.size(); i++) {
        if (seriesVector[i]->getYearWatched() == yearWatched) {
            temp << seriesVector[i]->getTitle() << "/" << seriesVector[i]->getYear() << "/" << seriesVector[i]->getType() << "/"
                 << seriesVector[i]->getCountry() << "/" << seriesVector[i]->getYearWatched() << "/" << endl;
        }
    }

    infile.close();
    temp.close();
    remove(filename.c_str());
    rename("temp.txt", filename.c_str());
}

void writeInBookFile(vector<shared_ptr<Book>> &bookVector) {
    string line;
    ifstream infile;
    infile.open("book_list.txt");
    ofstream temp;
    temp.open("temp.txt");

    int bookVector_size = bookVector.size();
    for (int i = 0; i < bookVector_size; i++) {
        temp << bookVector[i]->getColId() << "/" << bookVector[i]->getColNum() << "/" << bookVector[i]->getTitle() << "/" << endl;
    }

    infile.close();
    temp.close();
    remove("book_list.txt");
    rename("temp.txt", "book_list.txt");
}

void writeInBookColFile(vector<shared_ptr<BookCol>> &bookColVector) {
    string line;
    ifstream infile;
    infile.open("bookCol_list.txt");
    ofstream temp;
    temp.open("temp.txt");

    int bookColVector_size = bookColVector.size();
    for (int i = 0; i < bookColVector_size; i++) {
        temp << bookColVector[i]->getId() << "/" << bookColVector[i]->getType() << "/" << bookColVector[i]->getName() << "/" << endl;
    }

    infile.close();
    temp.close();
    remove("bookCol_list.txt");
    rename("temp.txt", "bookCol_list.txt");
}

void writeInBookFavFile(vector<shared_ptr<BookFav>> &bookFavVector) {
    string line;
    ifstream infile;
    infile.open("bookFav_list.txt");
    ofstream temp;
    temp.open("temp.txt");

    int bookFavVector_size = bookFavVector.size();
    for (int i = 0; i < bookFavVector_size; i++) {
        temp << bookFavVector[i]->getName() << "/" << endl;
    }

    infile.close();
    temp.close();
    remove("bookFav_list.txt");
    rename("temp.txt", "bookFav_list.txt");
}

void writeInPlaylistFile(vector<shared_ptr<Playlist>> &playlistVector) {
    string line;
    ifstream infile;
    infile.open("playlist_list.txt");
    ofstream temp;
    temp.open("temp.txt");

    int playlistVector_size = playlistVector.size();
    for (int i = 0; i < playlistVector_size; i++) {
        temp << playlistVector[i]->getId() << "/" << playlistVector[i]->getName() << "/" << endl;
    }

    infile.close();
    temp.close();
    remove("playlist_list.txt");
    rename("temp.txt", "playlist_list.txt");
}

void writeInSongFile(vector<shared_ptr<Music>> &musicVector) {
    string line;
    ifstream infile;
    infile.open("song_list.txt");
    ofstream temp;
    temp.open("temp.txt");

    int musicVector_size = musicVector.size();
    for (int i = 0; i < musicVector_size; i++) {
        temp << musicVector[i]->getId() << "/" << musicVector[i]->getTitle() << "/" << musicVector[i]->getArtist() << "/" << musicVector[i]->getWav() << "/" << endl;
    }

    infile.close();
    temp.close();
    remove("song_list.txt");
    rename("temp.txt", "song_list.txt");
}

void sortByTitle(vector<shared_ptr<Series>> &seriesVector) {
    if (seriesVector.size() > 1) {
        shared_ptr<Series> temp;
        for (int i = 0; i < seriesVector.size() - 1; i++) {
            for (int j = 0; j < seriesVector.size() - i - 1; j++) {
                if (seriesVector[j]->getTitle() > seriesVector[j + 1]->getTitle()) {
                    temp = seriesVector[j];
                    seriesVector[j] = seriesVector[j + 1];
                    seriesVector[j + 1] = temp;
                }
            }
        }
    }
}

void sortByYear(vector<shared_ptr<Series>> &seriesVector) {
    if (seriesVector.size() > 1) {
        shared_ptr<Series> temp;
        for (int i = 0; i < seriesVector.size() - 1; i++) {
            for (int j = 0; j < seriesVector.size() - i - 1; j++) {
                if (seriesVector[j]->getYear() > seriesVector[j + 1]->getYear()) {
                    temp = seriesVector[j];
                    seriesVector[j] = seriesVector[j + 1];
                    seriesVector[j + 1] = temp;
                }
            }
        }
    }
}

void sortByYearWatched(vector<shared_ptr<Series>> &seriesVector) {
    if (seriesVector.size() > 1) {
        shared_ptr<Series> temp;
        for (int i = 0; i < seriesVector.size() - 1; i++) {
            for (int j = 0; j < seriesVector.size() - i - 1; j++) {
                if (seriesVector[j]->getYearWatched() > seriesVector[j + 1]->getYearWatched()) {
                    temp = seriesVector[j];
                    seriesVector[j] = seriesVector[j + 1];
                    seriesVector[j + 1] = temp;
                }
            }
        }
    }
}

void sortBookColNum(vector<shared_ptr<Book>> &bookVector) {
    if (bookVector.size() > 1) {
        shared_ptr<Book> temp;
        for (int i = 0; i < bookVector.size() - 1; i++) {
            for (int j = 0; j < bookVector.size() - i - 1; j++) {
                if (bookVector[j]->getColNum() > bookVector[j + 1]->getColNum()) {
                    temp = bookVector[j];
                    bookVector[j] = bookVector[j + 1];
                    bookVector[j + 1] = temp;
                }
            }
        }
    }
}

int binarySearchTitle(vector<shared_ptr<Series>> &seriesVector, string title) {
    sortByTitle(seriesVector);

    int first, middle, last;
    first = 0;
    last = seriesVector.size() - 1;
    middle = (first + last) / 2;

    while (first <= last) {
        if (seriesVector[middle]->getTitle() == title) {
            return middle;
        }
        else {
            if (seriesVector[middle]->getTitle() < title)
                first = middle + 1;
            else
                last = middle - 1;
        }
        middle = (first + last) / 2;
    }
    return -1;
}

int binarySearchYear(vector<shared_ptr<Series>> &seriesVector, int year) {
    sortByYear(seriesVector);

    int first, middle, last;
    first = 0;
    last = seriesVector.size() - 1;
    middle = (first + last) / 2;

    while (first <= last) {
        if (seriesVector[middle]->getYear() == year) {
            return middle;
        }
        else {
            if (seriesVector[middle]->getYear() < year)
                first = middle + 1;
            else
                last = middle - 1;
        }
        middle = (first + last) / 2;
    }
    return -1;
}

int binarySearchYearWatched(vector<shared_ptr<Series>> &seriesVector, int yearWatched) {
    sortByYearWatched(seriesVector);

    int first, middle, last;
    first = 0;
    last = seriesVector.size() - 1;
    middle = (first + last) / 2;

    while (first <= last) {
        if (seriesVector[middle]->getYearWatched() == yearWatched) {
            return middle;
        }
        else {
            if (seriesVector[middle]->getYearWatched() < yearWatched)
                first = middle + 1;
            else
                last = middle - 1;
        }
        middle = (first + last) / 2;
    }
    return -1;
}

bool checkDuplicates(shared_ptr<Series> vector1, shared_ptr<Series> vector2) {
    if (vector1->equals(vector2))
        return true;
    else
        return false;
}

void removeDuplicates(vector<shared_ptr<Series>> &seriesVector, int currentYear) {
    sortByTitle(seriesVector);
    int count = 0;
    bool duplicates = false;

    for (int i = 0; i < seriesVector.size() - 1; i++) {
        for (int j = i + 1; j < seriesVector.size(); j++) {
            if (checkDuplicates(seriesVector[i], seriesVector[j])) {
                duplicates = true;
                seriesVector.erase(seriesVector.begin() + j);
                count++;
            }
        }
    }

    if (duplicates) {
        //clearTextFile();
        writeNewTextFile(seriesVector, currentYear);

        if (count == 1) {
            cout << "\n  " << count << " Duplicate Found: Removed\n";
        }
        else if (count > 1) {
            cout << "\n  " << count << " Duplicates Found: Removed\n";
        }
    }
}

void choicePlaylist(string c, vector<shared_ptr<Music>> &musicVector, vector<shared_ptr<Playlist>> &playlistVector, int total) {
    if (!(checkNumber(c))) {
        while (!(c == "B" || c == "b" || c == "Q" || c == "q" || c == "S" || c == "s" || c == "P" || c == "p" )) {
            cout << "  Select Option: ";
            getline(cin, c, '\n');
            choicePlaylist(c, musicVector, playlistVector, total);
        }

        if      (c == "S" || c == "s") { newSong(musicVector, playlistVector); }
        else if (c == "P" || c == "p") { newPlaylist(playlistVector);          }
        else if (c == "B" || c == "b") { printLine(); mainProgram(); }
        quit(c);
    }
    // If input is a number, display selected playlist
    else {
        while (!(stoi(c) > 0 && stoi(c) < total)) {
            cout << "  Select Option: ";
            getline(cin, c, '\n');
            choicePlaylist(c, musicVector, playlistVector, total);
        }

        int index = stoi(c) - 1;
        displayPlaylist(musicVector, playlistVector, playlistVector[index]->getName(), playlistVector[index]->getId());
    }
}

void choiceBook(string c, vector<shared_ptr<Book>> &bookVector, vector<shared_ptr<BookCol>> &bookColVector, vector<shared_ptr<BookFav>> &bookFavVector, int total) {
    if (!(checkNumber(c))) {
        while (!(c == "B" || c == "b" || c == "Q" || c == "q" ||
                 c == "N" || c == "n" || c == "R" || c == "r" || c == "C" || c == "c" || c == "E" || c == "e" || c == "F" || c == "f")) {
            cout << "  Select Option: ";
            getline(cin, c, '\n');
            choiceBook(c, bookVector, bookColVector, bookFavVector, total);
        }

        if      (c == "N" || c == "n") { addBook(bookVector, bookColVector);          }
        else if (c == "R" || c == "r") { removeBook(bookVector, bookColVector);       }
        else if (c == "C" || c == "c") { addCollection(bookVector, bookColVector);    }
        else if (c == "E" || c == "e") { removeCollection(bookVector, bookColVector); }
        else if (c == "F" || c == "f") { viewFavs(bookFavVector);                     }
        else if (c == "B" || c == "b") { printLine(); mainProgram(); }
        quit(c);
    }
    // If input is a number
    else {
        while (!(stoi(c) > 0 && stoi(c) < total)) {
            cout << "  Select Option: ";
            getline(cin, c, '\n');
            choiceBook(c, bookVector, bookColVector, bookFavVector, total);
        }
        displaySpecificCollection(bookVector, bookColVector, stoi(c));
    }
    mainBooks();
}
