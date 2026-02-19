#include <ctime>
#include <iostream>
#include <iomanip>
#include "header.h"
using namespace std;

int main() {
    mainProgram();
    return 0;
}

void mainProgram() {
    while (true) {
        cout << "\n\n"; centering("M E N U"); cout << "\n\n";
        cout << "                   [1]  Series\n";
        cout << "                   [2]  Book Collections\n";
        cout << "                   [3]  Playlists\n\n";
        cout << "  Q - Quit\n";
        cout << "  Select Option: ";
        string c;
        getline(cin, c, '\n');

        while (!(c == "Q" || c == "q" || c == "1" || c == "2" || c == "3")) {
            cout << "  Select Option: ";
            getline(cin, c, '\n');
        }

        if      (c == "1") { mainSeries();    }
        else if (c == "2") { mainBooks();     }
        else if (c == "3") { mainPlaylists(); }
        quit(c);
    }
}

void mainSeries() {
    time_t t = time(nullptr);
    tm *const pTInfo = localtime(&t);
    int currentYear = 1900 + pTInfo->tm_year; // Get current year

    vector<shared_ptr<Series>> seriesVector;
    vector<shared_ptr<Country>> countryVector;

    fillSeriesVector(seriesVector, "All_list.txt");
    fillCountryVector(countryVector, "country_list.txt");

    removeDuplicates(seriesVector, currentYear);

    string c;
    while (true) {
        printLine(); cout << "\n\n"; centering("<Series>"); cout << "\n\n";
        cout << "                   [1]  View All List\n";
        cout << "                   [2]  Search & Edit\n";
        cout << "                   [3]  Add\n";
        cout << "                   [4]  Remove\n\n";
        cout << "  B - Back\n";
        cout << "  Q - Quit\n";
        cout << "  Select Option: ";
        getline(cin, c, '\n');

        while (!(c == "Q" || c == "q" || c == "B" || c == "b" || c == "1" || c == "2" || c == "3" || c == "4")) {
            cout << "  Select Option: ";
            getline(cin, c, '\n');
        }

        if      (c == "1") { viewAllList(seriesVector);                        }
        else if (c == "2") { search(seriesVector, countryVector, currentYear); }
        else if (c == "3") { add(seriesVector, countryVector, currentYear);    }
        else if (c == "4") { remove(seriesVector, currentYear);                }
        else if (c == "B" || c == "b") { printLine(); mainProgram(); }
        quit(c);

        sortByTitle(seriesVector);
    }
}

void mainBooks() {
    vector<shared_ptr<Book>>    bookVector;     // Book lists vector
    vector<shared_ptr<BookCol>> bookColVector;  // Book collections vector
    vector<shared_ptr<BookFav>> bookFavVector;  // my MANNNNNN ><!

    fillBookVector(bookVector, "book_list.txt");
    fillBookColVector(bookColVector, "bookCol_list.txt");
    fillBookFavVector(bookFavVector, "bookFav_list.txt");

    string c;
    int check = 0;
    while (true) {
        printLine(); cout << "\n\n"; centering("<Book Collections>"); cout << "\n\n";

        int i = 1;
        // Display book collections
        for (vector<shared_ptr<BookCol>>::iterator iter = bookColVector.begin()+1; iter < bookColVector.end(); iter++) {
            if ((*iter)->getId() != 0 && (*iter)->getType() != "" && (*iter)->getName() != "") {
                cout << "                    " << i++ << ".  " << (*iter)->getName() << endl;
            }
        }

        // Check for books w/o collection
        for (vector<shared_ptr<Book>>::iterator iter = bookVector.begin(); iter < bookVector.end(); iter++) {
            if ((*iter)->getColId() == 0 && (*iter)->getColNum() == 0 && (*iter)->getTitle() != "") {
                check++;
            }
        }

        if (check > 0) {
            // Display books that don't belong to any collection
            cout << "\n     Others:\n";
            for (vector<shared_ptr<Book>>::iterator iter = bookVector.begin(); iter < bookVector.end(); iter++) {
                if ((*iter)->getColId() == 0 && (*iter)->getColNum() == 0 && (*iter)->getTitle() != "") {
                    cout << "             " << (*iter)->getTitle() << endl;
                }
            }
        }

        cout << "\n"; centering("B - Back                 N - Add New Book      ");
        cout << "\n"; centering("Q - Quit                 R - Remove Book       ");
        cout << "\n"; centering("                         C - Add New Collection");
        cout << "\n"; centering("                         E - Remove Collection ");
        cout << "\n"; centering("                         F - View Favs         ");
        cout << "\n\n  Select Option: ";
        string option;
        getline(cin, option, '\n');

        while (true) {
            // Resursion function to check input
            choiceBook(option, bookVector, bookColVector, bookFavVector, i);
        }
    }
}

void mainPlaylists() {
    vector<shared_ptr<Music>> musicVector;
    vector<shared_ptr<Playlist>> playlistVector;

    fillMusicVector(musicVector, "song_list.txt");
    fillPlaylistVector(playlistVector, "playlist_list.txt");

    string c;
	while (true){
        printLine(); cout << "\n\n"; centering("<Playlists>"); cout << "\n\n";

        int total = 1;
        for (vector<shared_ptr<Playlist>>::iterator iter = playlistVector.begin(); iter < playlistVector.end(); iter++) {
            cout << "                   [" << total << "]  " << (*iter)->getName() << "\n";
            total++;
        }

        cout << "\n"; centering("B - Back                       S - New Song    ");
        cout << "\n"; centering("Q - Quit                       P - New Playlist");
        cout << "\n\n  Select Option: ";
        getline(cin, c, '\n');

        while (true) {
            // Resursion function to check input
            choicePlaylist(c, musicVector, playlistVector, total);
        }
	}
}
