#include <algorithm>
#include <bits/stdc++.h>
#include <iostream>
#include <iomanip>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <memory>
#include <string>
#include <Windows.h>
#include "MMSystem.h"
#include "header.h"
using namespace std;

string mainDir = "..\\Main\\Tracks\\";

void displayPlaylist(vector<shared_ptr<Music>> &musicVector, vector<shared_ptr<Playlist>> &playlistVector, string name, int id) {
    cout << "\n"; centering("<" + name + "> Playlist"); cout << "\n\n";

    int iterIndex = 0, index = 0;
    vector<int> indexFound;

    int i = 1;
    for (vector<shared_ptr<Music>>::iterator iter = musicVector.begin(); iter < musicVector.end(); iter++) {
        if ((*iter)->getId() == id) {
            cout << setw(15) << right << i << "."; centering((*iter)->getTitle(), 24); cout << "\n";

            iterIndex = iter - musicVector.begin(); // Get index
            indexFound.push_back(iterIndex); // Push index number to vector
            i++;
        }
    }

    cout << "\n"; centering("B - Back                    P - Play Track     ");
    cout << "\n"; centering("Q - Quit                    D - Delete Playlist");
    cout << "\n"; centering("                            R - Rename Playlist");
    cout << "\n"; centering("                            X - Delete Song    ");
    cout << "\n\n  Select Option: ";
    string c;
    getline(cin, c, '\n');

    // Invalid Input
    while (!(((c == "P" || c == "p") && (i > 1)) || c == "D" || c == "d" || c == "R" || c == "r" || ((c == "X" || c == "x") && (i > 1)) || c == "B" || c == "b" || c == "Q" || c == "q")) {
        cout << "  Select Option: ";
        getline(cin, c, '\n');
    }

    if (c == "P" || c == "p"){
        cout << "  Select Track #: ";
        getline(cin, c, '\n');

        // Invalid Input
        while (!((checkNumber(c)) && (stoi(c) > 0 && stoi(c) < i))) {
            cout << "  Select Track #: ";
            getline(cin, c, '\n');
        }

        int vector_size = indexFound.size();
        for (int i = 0; i < vector_size; i++) {
            if (stoi(c) - 1 == i) {
                index = indexFound[i];
            }
        }

        cout << "\n  Now Playing:\n       " + musicVector[index]->getTitle() + " - " + musicVector[index]->getArtist() + "\n";

        // Get directory path and convert to const char for PlaySound() method
        string trackDir = mainDir + "\\" + musicVector[index]->getWav();
        const char * PATH = trackDir.c_str();

        PlaySound(TEXT(PATH), NULL, SND_ASYNC);

        displayPlaylist(musicVector, playlistVector, name, id);
    }
    else if (c == "D" || c == "d") {
        string confirm;
        while (!(confirm == "Y" || confirm == "y" || confirm == "N" || confirm == "n")) {
            cout << "  Are you sure you want to delete? (y/n): ";
            getline(cin, confirm, '\n');
        }
        if      (confirm == "Y" || confirm == "y") { deletePlaylist(musicVector, playlistVector, name, id);  }
        else if (confirm == "N" || confirm == "n") { displayPlaylist(musicVector, playlistVector, name, id); }
    }
    else if (c == "X" || c == "x") {
        deleteSong(musicVector, playlistVector, name, id);
    }
    else if (c == "R" || c == "r") { renamePlaylist(playlistVector, name); }
    else if (c == "B" || c == "b") { mainPlaylists(); }
    quit(c);
}

void deletePlaylist(vector<shared_ptr<Music>> &musicVector, vector<shared_ptr<Playlist>> &playlistVector, string name, int id) {
    int i = 0, index = 0;
    vector<int> indexFound;

    // Delete playlist name from playlistVector
    for (vector<shared_ptr<Playlist>>::iterator iter = playlistVector.begin(); iter < playlistVector.end(); iter++) {
        if ((*iter)->getName() == name) {
            index = iter - playlistVector.begin(); // Get index
            playlistVector.erase(playlistVector.begin() + index);
        }
    }

    // Get all index of songs that belong to the selected playlist
    for (vector<shared_ptr<Music>>::iterator iter = musicVector.begin(); iter < musicVector.end(); iter++) {
        if ((*iter)->getId() == id) {
            index = iter - musicVector.begin(); // Get index
            indexFound.push_back(index - i);
            i++;
        }
    }

    int indexfound_size = indexFound.size();
    for (int i = 0; i < indexfound_size; i++) {
        index = indexFound[i];
        musicVector.erase(musicVector.begin() + index);
    }

    writeInPlaylistFile(playlistVector);
    writeInSongFile(musicVector);

    cout << "\n"; centering("Delete Successfully!"); cout << "\n";
    mainPlaylists();
}

void deleteSong(vector<shared_ptr<Music>> &musicVector, vector<shared_ptr<Playlist>> &playlistVector, string name, int id) {
    int i = 0, index = 0;
    vector<int> indexFound;
    vector<shared_ptr<Music>> songVector;

    // Get all songs that belong to the selected playlist into new vector
    for (vector<shared_ptr<Music>>::iterator iter = musicVector.begin(); iter < musicVector.end(); iter++) {
        if ((*iter)->getId() == id) {
            songVector.push_back((*iter)); // Add songs to songVector

            index = iter - musicVector.begin();
            indexFound.push_back(index - i); // Get index to delete from musicVector
            i++;
        }
    }

    // Delete from musicVector
    int indexfound_size = indexFound.size();
    for (int i = 0; i < indexfound_size; i++) {
        index = indexFound[i];
        musicVector.erase(musicVector.begin() + index);
    }

    indexFound.clear();

    cout << "  Select Track to Delete: ";
    string c;
    getline(cin, c, '\n');

    // Invalid Input
    int songVector_size = songVector.size();
    while (!((checkNumber(c)) && (stoi(c) > 0 && stoi(c) < songVector_size + 1))) {
        cout << "  Select Track to Delete: ";
        getline(cin, c, '\n');
    }

    index = stoi(c) - 1;

    string title = songVector[index]->getTitle();

    // Delete selected song from songVector
    songVector.erase(songVector.begin() + index);

    // Push songVector to musicVector
    for (vector<shared_ptr<Music>>::iterator iter = songVector.begin(); iter < songVector.end(); iter++) {
        musicVector.push_back((*iter));
    }

    writeInSongFile(musicVector);

    cout << "\n"; centering("'" + title + "' is removed from '" + name + "' Playlist"); cout << "\n";

    displayPlaylist(musicVector, playlistVector, name, id);
}

void newSong(vector<shared_ptr<Music>> &musicVector, vector<shared_ptr<Playlist>> &playlistVector) {
    cout << "\n"; centering("New Song");
    cout << "\n                   Title: ";
    string title;
    getline(cin, title, '\n');

    cout << "                  Artist: ";
    string artist;
    getline(cin, artist, '\n');

    cout << "            Filename.wav: ";
    string filename;
    getline(cin, filename, '\n');

    while (!checkWavInput(filename, filename.length())) {
        cout << "            Filename.wav: ";
        getline(cin, filename, '\n');
    }
    cout << "\n";

    int total = 1;
    for (vector<shared_ptr<Playlist>>::iterator iter = playlistVector.begin(); iter < playlistVector.end(); iter++) {
        cout << "                   [" << total << "]  " << (*iter)->getName() << "\n";
        total++;
    }

    cout << "\n  Select Playlist: ";
    string pl;
    getline(cin, pl, '\n');

    while (!((checkNumber(pl)) && (stoi(pl) > 0 && stoi(pl) < total))) {
        cout << "  Select Playlist: ";
        getline(cin, pl, '\n');
    }

    int id, iterIndex = 0;
    string name;

    for (vector<shared_ptr<Playlist>>::iterator iter = playlistVector.begin(); iter < playlistVector.end(); iter++) {
        iterIndex = iter - playlistVector.begin(); // Get index
        if (stoi(pl) - 1 == iterIndex) {
            // Get both 'id' and 'name' for selected playlist
            id = (*iter)->getId();
            name = (*iter)->getName();
        }
    }

    shared_ptr<Music> temp = make_shared<Music>(id, title, artist, filename);
    musicVector.push_back(temp);

    writeInSongFile(musicVector);

    cout << "\n"; centering("'" + title + "' is added to '" + name + "' Playlist"); cout << "\n";

    displayPlaylist(musicVector, playlistVector, name, id);
}

void newPlaylist(vector<shared_ptr<Playlist>> &playlistVector) {
    cout << "\n"; centering("New Playlist");

    cout << "\n                Playlist: ";
    string name;
    getline(cin, name, '\n');
    cout << "\n";

    bool checkPl = false;
    // Check if playlist already existed
    for (vector<shared_ptr<Playlist>>::iterator iter = playlistVector.begin(); iter < playlistVector.end(); iter++) {
        if ((*iter)->getName() == name) {
            checkPl = true;
        }
    }

    if (checkPl) {
        cout << "  *(Error) Playlist already existed*\n";
    }
    else {
        int lastIndex = playlistVector.size() - 1;
        int id = playlistVector[lastIndex]->getId() + 1;

        shared_ptr<Playlist> temp = make_shared<Playlist>(id, name);
        playlistVector.push_back(temp);

        writeInPlaylistFile(playlistVector);

        centering("Add Successfully!"); cout << "\n";
    }
    mainPlaylists();
}

void renamePlaylist(vector<shared_ptr<Playlist>> &playlistVector, string name) {
    cout << "\n"; centering("Rename <" + name + "> Playlist");
    cout << "\n                New Name: ";
    string newName;
    getline(cin, newName, '\n');
    cout << "\n";

    int checkPl = 0;
    // Check if playlist already existed
    for (vector<shared_ptr<Playlist>>::iterator iter = playlistVector.begin(); iter < playlistVector.end(); iter++) {
        //cout << (*iter)->getName() << endl;
        if ((*iter)->getName() != newName) { // If new name does not match any of the existing playlist names, then allow renaming
            checkPl = 1;
        }
    }

    if (name == newName) {
        cout << "  *(Error) Same Name*\n";
    }
    else if (checkPl == 0) {
        cout << "  *(Error) Playlist already existed*\n";
    }
    else {
        for (vector<shared_ptr<Playlist>>::iterator iter = playlistVector.begin(); iter < playlistVector.end(); iter++) {
            if ((*iter)->getName() == name) {
                (*iter)->setName(newName);
            }
        }
        writeInPlaylistFile(playlistVector);
        centering("Rename Successfully!"); cout << "\n";
    }
    mainPlaylists();
}
