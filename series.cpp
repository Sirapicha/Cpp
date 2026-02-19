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

// View All List
void viewAllList(vector<shared_ptr<Series>> &seriesVector) {
    int count = 0;

    cout << endl;
    centering("All List");
    cout << endl << endl;

    for (vector<shared_ptr<Series>>::iterator iter = seriesVector.begin(); iter < seriesVector.end(); iter++) {
        cout << "          " << (*iter)->getTitle() << endl;
        count++;
    }
    cout << "\n  Total Count: " << count << endl;
}

// Search
void search(vector<shared_ptr<Series>> &seriesVector, vector<shared_ptr<Country>> &countryVector, int currentYear) {
    cout << endl;
    centering("Search By");
    cout << "\n                   [1]  Title & Edit\n";
    cout << "                   [2]  Year Released\n";
    cout << "                   [3]  Year Watched\n";
    cout << "                   [4]  Country & Type\n\n";
    cout << "  B - Back\n";
    cout << "  Select Option: ";
    string option;
    getline(cin, option, '\n');

    while (!(option == "1" || option == "2" || option == "3" || option == "4" || option == "B" || option == "b")) {
        cout << "  Select Option: ";
        getline(cin, option, '\n');
    }

    if      (option == "1") { searchTitle(seriesVector, countryVector, currentYear); }
    else if (option == "2") { searchYearReleased(seriesVector);                      }
    else if (option == "3") { searchYearWatched(seriesVector);                       }
    else if (option == "4") { searchCountryType(seriesVector, countryVector);        }
    else if (option == "B" || option == "b") { mainSeries(); }
}

// Search By Title
void searchTitle(vector<shared_ptr<Series>> &seriesVector, vector<shared_ptr<Country>> &countryVector, int currentYear) {
    cout << endl;
    centering("Search By <Title>");
    cout << "\n                   Title: ";
    string title;
    getline(cin, title, '\n');

    int count = 0, iterIndex = 0, index = 0;
    vector<int> indexFound;
    string option;

    // Count number of title found in vector that match/are substring of the inputted title
    for (vector<shared_ptr<Series>>::iterator iter = seriesVector.begin(); iter < seriesVector.end(); iter++) {
        // if (allLowCap((*iter)->getTitle()) == allLowCap(title)){
        if ((allLowCap((*iter)->getTitle())).find(allLowCap(title)) != std::string::npos) {
            iterIndex = iter - seriesVector.begin(); // Get index
            indexFound.push_back(iterIndex); // Push index to vector
        }
    }

    if (indexFound.size() == 0) {
        cout << "\n  Title Not Found\n";
    }
    else if (indexFound.size() == 1) {
        index = indexFound[0];

        cout << "\n  " << seriesVector[index]->getTitle() << endl;
        cout << "  Year: " << seriesVector[index]->getYear() << endl;
        cout << "  Country: " << seriesVector[index]->getCountry() << endl;
        cout << "  Type: " << seriesVector[index]->getType() << endl << endl;

        cout << "  E - Edit\n";
        cout << "  B - Back\n";
        cout << "  Select Option: ";
        getline(cin, option, '\n');

        // Invalid Input
        while (!(option == "E" || option == "e" || option == "B" || option == "b")) {
            cout << "  Select Option: ";
            getline(cin, option, '\n');
        }

        if (option == "E" || option == "e") {
            edit(seriesVector, countryVector, currentYear, index);
        }
        else if (option == "B" || option == "b") {
            mainSeries();
        }
    }
    else if (indexFound.size() > 1) {
        count = 0;
        int vector_size = indexFound.size();

        for (int i = 0; i < vector_size; i++) {
            index = indexFound[i];

            cout << "\n  " << i + 1 << ". " << seriesVector[index]->getTitle() << endl;
            cout << "     Year: " << seriesVector[index]->getYear() << endl;
            cout << "     Country: " << seriesVector[index]->getCountry() << endl;
            cout << "     Type: " << seriesVector[index]->getType() << endl;
            count++;
        }

        cout << "\n  E - Edit\n";
        cout << "  B - Back\n";
        cout << "  Select Option: ";
        getline(cin, option, '\n');

        // Invalid Input
        while (!(option == "E" || option == "e" || option == "B" || option == "b")) {
            cout << "  Select Option: ";
            getline(cin, option, '\n');
        }

        if (option == "E" || option == "e") {
            cout << "  Select No. to Edit: ";
            string num;
            getline(cin, num, '\n');

            // Invalid Input
            while (!((checkNumber(num)) && (stoi(num) > 0 && stoi(num) <= count))) {
                cout << "  Select No. to Edit: ";
                getline(cin, num, '\n');
            }

            for (int i = 0; i < count; i++) {
                if (stoi(num) - 1 == i) {
                    index = indexFound[i];
                }
            }
            edit(seriesVector, countryVector, currentYear, index);
        }
        else if (option == "B" || option == "b") {
            mainSeries();
        }
    }
}

void edit(vector<shared_ptr<Series>> &seriesVector, vector<shared_ptr<Country>> &countryVector, int currentYear, int index) {
    cout << endl;
    centering("Edit");
    cout << "\n                   [1]  Title: " << seriesVector[index]->getTitle() << "\n";
    cout << "                   [2]  Year: " << seriesVector[index]->getYear() << "\n";
    cout << "                   [3]  Country: " << seriesVector[index]->getCountry() << "\n";
    cout << "                   [4]  Type: " << seriesVector[index]->getType() << "\n\n";
    cout << "  C - Cancel\n";
    cout << "  Select Option: ";
    string option;
    getline(cin, option, '\n');

    // Invalid Input
    while (!(option == "1" || option == "2" || option == "3" || option == "4" || option == "C" || option == "c")) {
        cout << "  Select Option: ";
        getline(cin, option, '\n');
    }

    if (option == "1") {
        cout << endl;
        centering("Edit <Title>");
        cout << "\n           Current Title: " << seriesVector[index]->getTitle();
        cout << "\n               New Title: ";
        string title;
        getline(cin, title, '\n');

        if (title == seriesVector[index]->getTitle()) {
            cout << "\n  *(Error) Same Title*" << endl;
            mainSeries();
        }

        cout << endl;
        centering("Update Successfully!");

        cout << "\n\n  " << seriesVector[index]->getTitle() << " -> " << title << endl;
        cout << "  Year: " << seriesVector[index]->getYear() << endl;
        cout << "  Country: " << seriesVector[index]->getCountry() << endl;
        cout << "  Type: " << seriesVector[index]->getType() << endl;

        /*
        shared_ptr<Series> temp = make_shared<Series>(title,
        seriesVector[index]->getYear(), seriesVector[index]->getType(), seriesVector[index]->getCountry(), seriesVector[index]->getYearWatched());

        seriesVector.push_back(temp);

        seriesVector.erase(seriesVector.begin() + index);
        clearTextFile();
        */

        seriesVector[index]->setTitle(title);
        writeNewTextFile(seriesVector, currentYear);
    }
    else if (option == "2") {
        cout << endl;
        centering("Edit <Year>");
        cout << "\n            Current Year: " << seriesVector[index]->getYear();
        cout << "\n                New Year: ";
        string year;
        getline(cin, year, '\n');

        while ((!checkNumber(year)) || (year.size() != 4)) {
            cout << "                New Year: ";
            getline(cin, year, '\n');
        }

        if (stoi(year) == seriesVector[index]->getYear()) {
            cout << "\n  *(Error) Same Year*" << endl;
            mainSeries();
        }

        cout << endl;
        centering("Update Successfully!");

        cout << "\n\n  " << seriesVector[index]->getTitle() << endl;
        cout << "  Year: " << seriesVector[index]->getYear() << " -> " << year << endl;
        cout << "  Country: " << seriesVector[index]->getCountry() << endl;
        cout << "  Type: " << seriesVector[index]->getType() << endl;

        seriesVector[index]->setYear(stoi(year));
        writeNewTextFile(seriesVector, currentYear);
    }
    else if (option == "3") {
        cout << endl;
        centering("Edit <Country>");
        cout << "\n         Current Country: " << seriesVector[index]->getCountry() << endl << endl;

        int i = 1;
        for (vector<shared_ptr<Country>>::iterator iter = countryVector.begin(); iter < countryVector.end(); iter++) {
            cout << "                   [" << (*iter)->getNum() << "]" << "  " << (*iter)->getCnty() << endl;
            i++;
        }

        cout << "\n  Select New Country: ";
        string newCountry;
        getline(cin, newCountry, '\n');

        // Invalid Input
        while (!((checkNumber(newCountry)) && (stoi(newCountry) > 0 && stoi(newCountry) < i))) {
            cout << "  Select New Country: ";
            getline(cin, newCountry, '\n');
        }

        string newCty;
        for (vector<shared_ptr<Country>>::iterator iter = countryVector.begin(); iter < countryVector.end(); iter++) {
            if ((*iter)->getNum() == stoi(newCountry)) {
                newCty = (*iter)->getCnty();
            }
        }

        if (newCty == seriesVector[index]->getCountry()) {
            cout << "\n  *(Error) Same Country*" << endl;
            mainSeries();
        }

        cout << endl;
        centering("Update Successfully!");

        cout << "\n\n  " << seriesVector[index]->getTitle() << endl;
        cout << "  Year: " << seriesVector[index]->getYear() << endl;
        cout << "  Country: " << seriesVector[index]->getCountry() << " -> " << newCty << endl;
        cout << "  Type: " << seriesVector[index]->getType() << endl;

        seriesVector[index]->setCountry(newCty);
        writeNewTextFile(seriesVector, currentYear);
    }
    else if (option == "4") {
        cout << endl;
        centering("Edit <Type>");
        cout << "\n            Current Type: " << seriesVector[index]->getType() << endl << endl;
        cout << "                   [1]  Series\n";
        cout << "                   [2]  Movie\n\n";
        cout << "  Select New Type: ";
        string newType;
        getline(cin, newType, '\n');

        // Invalid Input
        while (!(newType == "1" || newType == "2")) {
            cout << "  Select New Type: ";
            getline(cin, newType, '\n');
        }

        if (newType == "1") {
            newType = "Series";
        }
        else if (newType == "2") {
            newType = "Movie";
        }

        if (newType == seriesVector[index]->getType()) {
            cout << "\n  *(Error) Same Type*" << endl;
            mainSeries();
        }

        cout << endl;
        centering("Update Successfully!");

        cout << "\n\n  " << seriesVector[index]->getTitle() << endl;
        cout << "  Year: " << seriesVector[index]->getYear() << endl;
        cout << "  Country: " << seriesVector[index]->getCountry() << endl;
        cout << "  Type: " << seriesVector[index]->getType() << " -> " << newType << endl;

        seriesVector[index]->setType(newType);
        writeNewTextFile(seriesVector, currentYear);
    }
    else if (option == "C" || option == "c") {
        mainSeries();
    }
}

// Search By Year Released
void searchYearReleased(vector<shared_ptr<Series>> &seriesVector) {
    cout << endl;
    centering("Search By <Year Released>");
    cout << "\n                       Year: ";
    string year;
    getline(cin, year, '\n');

    while ((!checkNumber(year)) || (year.size() != 4)) {
        cout << "                       Year: ";
        getline(cin, year, '\n');
    }

    int result = binarySearchYear(seriesVector, stoi(year));

    if (result == -1) {
        cout << "\n  Year Not Found\n";
    }
    else {
        int count = 0;
        cout << "\n                         " << spacing(year) << endl << endl;
        for (vector<shared_ptr<Series>>::iterator iter = seriesVector.begin(); iter < seriesVector.end(); iter++) {
            if ((*iter)->getYear() == stoi(year)) {
                cout << "          " << (*iter)->getTitle() << endl;
                count++;
            }
        }
        cout << "\n  Total Count: " << count << endl;
    }
}

// Search By Year Watched
void searchYearWatched(vector<shared_ptr<Series>> &seriesVector) {
    cout << endl;
    centering("Search By <Year Watched>");
    cout << "\n                       Year: ";
    string yearWatched;
    getline(cin, yearWatched, '\n');

    while ((!checkNumber(yearWatched)) || (yearWatched.size() != 4)) {
        cout << "                       Year: ";
        getline(cin, yearWatched, '\n');
    }

    int result = binarySearchYearWatched(seriesVector, stoi(yearWatched));

    if (result == -1) {
        cout << "\n  Year Not Found\n";
    }
    else {
        int count = 0;
        cout << "\n                         " << spacing(yearWatched) << endl << endl;
        for (vector<shared_ptr<Series>>::iterator iter = seriesVector.begin(); iter < seriesVector.end(); iter++) {
            if ((*iter)->getYearWatched() == stoi(yearWatched)) {
                cout << "          " << (*iter)->getTitle() << endl;
                count++;
            }
        }
        cout << "\n  Total Count: " << count << endl;
    }
}

// Search By Country & Type
void searchCountryType(vector<shared_ptr<Series>> &seriesVector, vector<shared_ptr<Country>> &countryVector) {
    cout << endl;
    centering("Search By <Country & Type>");
    cout << endl;

    int i = 1;
    for (vector<shared_ptr<Country>>::iterator iter = countryVector.begin(); iter < countryVector.end(); iter++) {
        cout << "                   [" << (*iter)->getNum() << "]" << "  " << (*iter)->getCnty() << endl;
        i++;
    }
    cout << "\n  Select Country: ";
    string country;
    getline(cin, country, '\n');

    // Invalid Input
    while (!((checkNumber(country)) && (stoi(country) > 0 && stoi(country) < i))) {
        cout << "  Select Country: ";
        getline(cin, country, '\n');
    }

    string people, cty;
    for (vector<shared_ptr<Country>>::iterator iter = countryVector.begin(); iter < countryVector.end(); iter++) {
        if ((*iter)->getNum() == stoi(country)) {
            cty = (*iter)->getCnty();
            people = (*iter)->getPeople();
        }
    }

    cout << endl;
    centering("Search <" + people + ">");
    cout << "\n                   [1]  Series\n";
    cout << "                   [2]  Movie\n\n";
    cout << "  Select Type: ";
    string type;
    getline(cin, type, '\n');

    while (!(type == "1" || type == "2")) {
        cout << "  Select Type: ";
        getline(cin, type, '\n');
    }

    string str, typ;
    if (type == "1") {
        typ = "Series";
        str = "<" + people + "> Series";
    }
    else if (type == "2") {
        typ = "Movie";
        str = "<" + people + "> Movie";
    }

    int count = 0;
    int vector_size = seriesVector.size();

    for (int i = 0; i < vector_size; i++) {
        if (seriesVector[i]->getCountry() == cty && seriesVector[i]->getType() == typ) {
            count++;
        }
    }

    cout << endl;
    centering(str);

    if (count == 0) {
        cout << "\n\n  Title Not Found\n";
    }
    else {
        cout << endl << endl;
        int vector_size = seriesVector.size();

        for (int i = 0; i < vector_size; i++) {
            if (seriesVector[i]->getCountry() == cty && seriesVector[i]->getType() == typ) {
                cout << "          " << seriesVector[i]->getTitle() << endl;
            }
        }
        cout << "\n  Total Count: " << count << endl;
    }
}

// Add
void add(vector<shared_ptr<Series>> &seriesVector, vector<shared_ptr<Country>> &countryVector, int currentYear) {
    cout << endl;
    centering("Add");
    cout << "\n                   [1]  Series\n";
    cout << "                   [2]  Movie\n\n";
    cout << "  Select Type: ";
    string type;
    getline(cin, type, '\n');

    while (!(type == "1" || type == "2")) {
        cout << "  Select Type: ";
        getline(cin, type, '\n');
    }

    string typ;
    if (type == "1") {
        typ = "Series";
    }
    else if (type == "2") {
        typ = "Movie";
    }

    cout << endl;
    centering("Add <" + typ + ">");
    cout << "\n                   Title: ";
    string title;
    getline(cin, title, '\n');

    cout << "                    Year: ";
    string year;
    getline(cin, year, '\n');

    // Invalid Input
    while (!((checkNumber(year)) && (year.size() == 4) && (stoi(year) <= currentYear))) {
        cout << "                    Year: ";
        getline(cin, year, '\n');
    }
    cout << endl;

    int i = 1;
    for (vector<shared_ptr<Country>>::iterator iter = countryVector.begin(); iter < countryVector.end(); iter++) {
        cout << "                   [" << (*iter)->getNum() << "]" << "  " << (*iter)->getCnty() << endl;
        i++;
    }
    cout << "\n  Select Country: ";
    string country;
    getline(cin, country, '\n');

    // Invalid Input
    while (!((checkNumber(country)) && (stoi(country) > 0 && stoi(country) < i))) {
        cout << "  Select Country: ";
        getline(cin, country, '\n');
    }

    string cty;
    for (vector<shared_ptr<Country>>::iterator iter = countryVector.begin(); iter < countryVector.end(); iter++) {
        if ((*iter)->getNum() == stoi(country)) {
            cty = (*iter)->getCnty();
        }
    }

    int vector_size = seriesVector.size();

    // Check duplicate
    for (int i = 0; i < vector_size; i++) {
        if (seriesVector[i]->getTitle() == title && seriesVector[i]->getYear() == stoi(year) &&
            seriesVector[i]->getType() == typ && seriesVector[i]->getCountry() == cty) {
            cout << "\n  '" << title << "' has been added." << endl;
            mainSeries();
        }
    }

    shared_ptr<Series> temp = make_shared<Series>(title, stoi(year), typ, cty, currentYear);
    seriesVector.push_back(temp);

    //clearTextFile();
    writeNewTextFile(seriesVector, currentYear);

    cout << endl;
    centering("Add Successfully!");
    cout << "\n\n  " << title << endl;
    cout << "  Year: " << year << endl;
    cout << "  Country: " << cty << endl;
    cout << "  Type: " << typ << endl;
}

// Remove
void remove(vector<shared_ptr<Series>> &seriesVector, int currentYear) {
    cout << endl;
    centering("Remove");
    cout << "\n                   Title: ";
    string title, line;
    getline(cin, title, '\n');

    int count = 0, iterIndex = 0, index = 0;
    vector<int> indexFound;
    string option;

    for (vector<shared_ptr<Series>>::iterator iter = seriesVector.begin(); iter < seriesVector.end(); iter++) {
        if ((allLowCap((*iter)->getTitle())).find(allLowCap(title)) != std::string::npos) {
            iterIndex = iter - seriesVector.begin(); // Get index
            indexFound.push_back(iterIndex); // Push index number to vector
        }
    }

    if (indexFound.size() == 0) {
        cout << "\n  Title Not Found\n";
    }
    else if (indexFound.size() == 1) {
        index = indexFound[0];

        cout << "\n  " << seriesVector[index]->getTitle() << endl;
        cout << "  Year: " << seriesVector[index]->getYear() << endl;
        cout << "  Country: " << seriesVector[index]->getCountry() << endl;
        cout << "  Type: " << seriesVector[index]->getType() << endl << endl;

        cout << "  Are you sure you want to delete? (y/n): ";
        string confirm;
        getline(cin, confirm, '\n');

        // Invalid Input
        while (!(confirm == "Y" || confirm == "y" || confirm == "N" || confirm == "n")) {
            cout << "  Are you sure you want to delete? (y/n): ";
            getline(cin, confirm, '\n');
        }

        if (confirm == "Y" || confirm == "y") {
            seriesVector.erase(seriesVector.begin() + index);
            //clearTextFile();
            writeNewTextFile(seriesVector, currentYear);

            cout << "\n";
            centering("Removed Successfully!");
            cout << "\n";
        }
        else if (confirm == "N" || confirm == "n") {
            mainSeries();
        }
    }
    else if (indexFound.size() > 1) {
        count = 0;
        int vector_size = indexFound.size();

        for (int i = 0; i < vector_size; i++) {
            index = indexFound[i];

            cout << "\n  " << i + 1 << ". " << seriesVector[index]->getTitle() << endl;
            cout << "     Year: " << seriesVector[index]->getYear() << endl;
            cout << "     Country: " << seriesVector[index]->getCountry() << endl;
            cout << "     Type: " << seriesVector[index]->getType() << endl;
            count++;
        }

        cout << "\n  C - Cancel";
        cout << "\n  Select No. to Delete: ";
        string option;
        getline(cin, option, '\n');

        // Invalid Input
        while (!(((checkNumber(option)) && (stoi(option) > 0 && stoi(option) <= count)) || (option == "C" || option == "c"))) {
            cout << "  Select No. to Delete: ";
            getline(cin, option, '\n');
        }

        if (option == "C" || option == "c") {
            mainSeries();
        }
        else {
            for (int i = 0; i < count; i++) {
                if (stoi(option) - 1 == i) {
                    index = indexFound[i];
                }
            }

            cout << "\n  " << seriesVector[index]->getTitle() << endl;
            cout << "  Year: " << seriesVector[index]->getYear() << endl;
            cout << "  Country: " << seriesVector[index]->getCountry() << endl;
            cout << "  Type: " << seriesVector[index]->getType() << endl << endl;

            cout << "  Are you sure you want to delete? (y/n): ";
            string confirm;
            getline(cin, confirm, '\n');

            while (!(confirm == "Y" || confirm == "y" || confirm == "N" || confirm == "n")) {
                cout << "  Are you sure you want to delete? (y/n): ";
                getline(cin, confirm, '\n');
            }

            if (confirm == "Y" || confirm == "y") {
                seriesVector.erase(seriesVector.begin() + index);
                //clearTextFile();
                writeNewTextFile(seriesVector, currentYear);

                cout << "\n";
                centering("Remove Successfully!");
                cout << "\n";
            }
            else if (confirm == "N" || confirm == "n") {
                mainSeries();
            }
        }
    }
}

