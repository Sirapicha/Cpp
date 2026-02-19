#include <array>
#include <cctype>
#include <ctime>
#include <ctype.h>
#include <fstream>
#include <iomanip>
#include <ios>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdio.h>
#include <string>
#include <vector>
#include "header.h"
using namespace std;

void addBook(vector<shared_ptr<Book>> &bookVector, vector<shared_ptr<BookCol>> &bookColVector) {
    cout << endl; centering("Add New Book");

    cout << "\n              Book Title: ";
    string title;
    getline(cin, title, '\n');

    int i = 0; cout << endl;
    for (vector<shared_ptr<BookCol>>::iterator iter = bookColVector.begin(); iter < bookColVector.end(); iter++) {
        cout << "                   [" << i++ << "]  " << (*iter)->getName() << endl;
    }

    cout << "\n  Select Collection: ";
    string col;
    getline(cin, col, '\n');

    while (!((checkNumber(col)) && (stoi(col) >= 0 && stoi(col) < i))) {
        cout << "  Select Collection: ";
        getline(cin, col, '\n');
    }

    int colId = bookColVector[stoi(col)]->getId(); // Get id of collection
    int index = stoi(col);                         // Get index from input

    // Add book based on collection type
    if (bookColVector[index]->getType() == "BS") { // If book series, input book number
        cout << endl; centering(bookColVector[index]->getName() + " #: ");
        string colNum;
        getline(cin, colNum, '\n');

        while (!(checkNumber(colNum))) {
            centering(bookColVector[index]->getName() + " #: ");
            getline(cin, colNum, '\n');
        }

        // Check if book number already existed
        bool checkExistedColNum = false;
        for (vector<shared_ptr<Book>>::iterator iter = bookVector.begin(); iter < bookVector.end(); iter++) {
            if ((*iter)->getColId() == colId && (*iter)->getColNum() == stoi(colNum)) {
                checkExistedColNum = true;
            }
        }

        if (checkExistedColNum) {
            cout << "\n  *(Error) Book Number Already Existed*\n";
        }
        else {
            shared_ptr<Book> temp = make_shared<Book>(colId, stoi(colNum), title);
            bookVector.push_back(temp);

            writeInBookFile(bookVector);

            cout << endl; centering("Add Successfully!"); cout << "\n";
            displaySpecificCollection(bookVector, bookColVector, index);
        }
    }
    // If not book series w/ collection, colNum is zero
    else if (bookColVector[index]->getType() == "BC" && colId != 0) {
        shared_ptr<Book> temp = make_shared<Book>(colId, 0, title);
        bookVector.push_back(temp);

        writeInBookFile(bookVector);
        cout << endl; centering("Add Successfully!"); cout << "\n";
        displaySpecificCollection(bookVector, bookColVector, index);
    }
    // If not book series w/o collection, colId & colNum is zero
    else if (bookColVector[index]->getType() == "BC" && colId == 0) {
        shared_ptr<Book> temp = make_shared<Book>(colId, 0, title);
        bookVector.push_back(temp);

        writeInBookFile(bookVector);
        cout << endl; centering("Add Successfully!"); cout << "\n";
    }
}

void removeBook(vector<shared_ptr<Book>> &bookVector, vector<shared_ptr<BookCol>> &bookColVector) {
    cout << endl; centering("Remove Book");

    cout << "\n              Book Title: ";
    string title;
    getline(cin, title, '\n');

    int i = 0, index = 0;
    bool found = false;
    for (vector<shared_ptr<Book>>::iterator iter = bookVector.begin(); iter < bookVector.end(); iter++) {
        if ((*iter)->getTitle() == title) {
            index = i;
            found = true;
        }
        i++;
    }

    if (found == false) {
        cout << "\n  *(Error) Book Title Does Not Exist*\n";
    }
    else {
        bookVector.erase(bookVector.begin() + index);
        writeInBookFile(bookVector);
        cout << endl; centering("Remove Successfully!"); cout << "\n";
    }
}

void addCollection(vector<shared_ptr<Book>> &bookVector, vector<shared_ptr<BookCol>> &bookColVector) {
    cout << endl; centering("Add New Collection");

    cout << "\n         Collection Name: ";
    string name;
    getline(cin, name, '\n');

    int i = 0;
    bool checkName = false;
    for (vector<shared_ptr<BookCol>>::iterator iter = bookColVector.begin(); iter < bookColVector.end(); iter++) {
        if ((*iter)->getName() == name) {
            checkName = true;
        }
        i++;
    }

    cout << "\n";
    if (checkName) {
        cout << "  *(Error) Collection Already Existed*\n";
    }
    else {
        string type;
        while (!(type == "Y" || type == "y" || type == "N" || type == "n")) {
            cout << "  Is collection a book series? (y/n): ";
            getline(cin, type, '\n');
        }

        if (type == "Y" || type == "y") {
            type = "BS";
        }
        else if (type == "N" || type == "n") {
            type = "BC";
        }

        // Get id of last collection, then increment for new collection
        shared_ptr<BookCol> temp = make_shared<BookCol>((bookColVector[bookColVector.size()-1]->getId())+1, type, name);
        bookColVector.push_back(temp);

        writeInBookColFile(bookColVector);
        cout << endl; centering("Add Successfully!"); cout << "\n";
    }
}

void removeCollection(vector<shared_ptr<Book>> &bookVector, vector<shared_ptr<BookCol>> &bookColVector) {
    cout << endl; centering("Remove Collection");

    cout << "\n         Collection Name: ";
    string name;
    getline(cin, name, '\n');

    int i = 0, index = 0, index2 = 0;
    bool found = false;
    for (vector<shared_ptr<BookCol>>::iterator iter = bookColVector.begin(); iter < bookColVector.end(); iter++) {
        if ((*iter)->getName() == name) {
            index = i;
            found = true;
        }
        i++;
    }

    if (found == false) {
        cout << "\n  *(Error) Collection Does Not Exist*\n";
    }
    else {
        // Remove all books from chosen collection, re-initialize i
        i = 0; vector<int> indexFound;

        // Get all books that belong to chosen collection into new vector
        for (vector<shared_ptr<Book>>::iterator iter = bookVector.begin(); iter < bookVector.end(); iter++) {
            if ((*iter)->getColId() == bookColVector[index]->getId()) {
                index2 = iter - bookVector.begin();
                indexFound.push_back(index2 - i);
                i++;
            }
        }

        int indexfound_size = indexFound.size();
        for (int i = 0; i < indexfound_size; i++) {
            index2 = indexFound[i];
            bookVector.erase(bookVector.begin() + index2);
        }

        // Remove chosen collection
        bookColVector.erase(bookColVector.begin() + index);

        writeInBookFile(bookVector);
        writeInBookColFile(bookColVector);

        cout << endl; centering("Remove Successfully!"); cout << endl;
    }
}

void displaySpecificCollection(vector<shared_ptr<Book>> &bookVector, vector<shared_ptr<BookCol>> &bookColVector, int index) {
    cout << endl; centering("~ " + bookColVector[index]->getName() + " ~"); cout << endl << endl;

    int count = 0;
    vector<shared_ptr<Book>> selectedCol;

    int colId = bookColVector[index]->getId(); // Get id of collection

    // Get all books from selected collection
    for (vector<shared_ptr<Book>>::iterator iter = bookVector.begin(); iter < bookVector.end(); iter++) {
        if ((*iter)->getColId() ==  colId) {
            selectedCol.push_back((*iter)); // New vector to store books under selected collection
        }
    }

    // Book series
    if (bookColVector[index]->getType() == "BS") {
        sortBookColNum(selectedCol); // Sort collection numbers for displaying

        // Display books from selectedCol vector
        for (vector<shared_ptr<Book>>::iterator iter = selectedCol.begin(); iter < selectedCol.end(); iter++) {
            cout << "            " << (*iter)->getTitle() << " (" << bookColVector[index]->getName() << " #" << (*iter)->getColNum() << ")" << endl;
            count++;
        }
    }
    // Collection of stanalones
    else if (bookColVector[index]->getType() == "BC") {
        for (vector<shared_ptr<Book>>::iterator iter = selectedCol.begin(); iter < selectedCol.end(); iter++) {
            cout << "            " << (*iter)->getTitle() << endl;
            count++;
        }
    }
    cout << "\n  Collection has " << count << " books." << endl;
}

void viewFavs(vector<shared_ptr<BookFav>> &bookFavVector) {
    int count = 0;
    string name;

    cout << endl;
    for (vector<shared_ptr<BookFav>>::iterator iter = bookFavVector.begin(); iter < bookFavVector.end(); iter++) {
        if ((*iter)->getName() != "") {
            centering((*iter)->getName()); cout << endl;
            count++;
        }
    }

    cout << "\n"; centering("Current: " + to_string(count));
    cout << "\n"; centering("B - Back                             A - Add   ");
    cout << "\n"; centering("Q - Quit                             R - Remove");

    string option; cout << endl << endl;
    while (!(option == "B" || option == "b" || option == "Q" || option == "q" || option == "A" || option == "a" || option == "R" || option == "r")) {
        cout << "  Select Option: ";
        getline(cin, option, '\n');
    }

    if (option == "A" || option == "a") {
        cout << "  Name to Add: ";
        getline(cin, name, '\n');

        // Check if name already existed
        bool found = false;
        for (vector<shared_ptr<BookFav>>::iterator iter = bookFavVector.begin(); iter < bookFavVector.end(); iter++) {
            if (allLowCap((*iter)->getName()) == allLowCap(name)) {
                found = true;
            }
        }

        if (found) {
            cout << "\n  *(Error) Name Already Existed*\n";
            viewFavs(bookFavVector);
        }
        else {
            shared_ptr<BookFav> temp = make_shared<BookFav>(name);
            bookFavVector.push_back(temp);

            writeInBookFavFile(bookFavVector);
            viewFavs(bookFavVector);
        }
    }
    else if (option == "R" || option == "r") {
        cout << "  Name to Remove: ";
        getline(cin, name, '\n');

        int i = 0, index = 0;
        bool found = false;
        for (vector<shared_ptr<BookFav>>::iterator iter = bookFavVector.begin(); iter < bookFavVector.end(); iter++) {
            if ((*iter)->getName() == name) {
                index = i;
                found = true;
            }
            i++;
        }

        if (found == false) {
            cout << "\n  *(Error) Name Does Not Exist*\n";
            viewFavs(bookFavVector);
        }
        else {
            bookFavVector.erase(bookFavVector.begin() + index);

            writeInBookFavFile(bookFavVector);
            viewFavs(bookFavVector);
        }
    }
    else if (option == "B" || option == "b") { mainBooks(); }
    quit(option);
}


