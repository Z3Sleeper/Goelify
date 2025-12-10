//
//  main.cpp
//  CIS22c final project
//
//

#include "BST.h"
#include "BSTNode.h"
#include "Hash.h"
#include "LinkedList.h"
#include "Node.h"
#include "PLAYLIST.h"
#include "SONG.h"
#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

int fileLength(ifstream &file);
void addToLibrary(string name, string artist, string album, string genre, Hash<songName> &nameLibrary, BST<songArtist> &artistLibrary);
void deleteFromLibrary(string name, Hash<songName> &nameLibrary, BST<songArtist> &artistLibrary);
void addToPlaylistLibrary(string name, LinkedList<Playlist> &playlistLibrary);
void deleteFromPlaylistLibrary(string name, LinkedList<Playlist> &playlistLibrary);
void printPlaylistLibraryPlaylists(LinkedList<Playlist> &playlistLibrary, Playlist tempPlaylist);


int main()
{
	ifstream inputFile;
	inputFile.open("Songlist.txt");
	if (inputFile.fail())
	{
		cout << "Input file \"Songlist.txt\" not found. Exiting the program." << endl;
		system("pause");
		exit(EXIT_FAILURE);
	}

	int size = fileLength(inputFile) * 1.3 + 1;
	inputFile.close();
	inputFile.open("Songlist.txt");

	LinkedList<Playlist> playlistLibrary;
	Hash<songName> nameLibrary(size);
	BST<songArtist> artistLibrary;

	string name;
	string artist;
	string album;
	string genre;

	while (!inputFile.eof() && getline(inputFile, name, '|')) {
			getline(inputFile, artist, '|');
			getline(inputFile, album, '|');
			getline(inputFile, genre, '\n');

			songName *tempName = new songName(name, artist, album, genre);
			songArtist *tempArtist = new songArtist(name, artist, album, genre);

			nameLibrary.insertItem(*tempName);
			artistLibrary.insert(*tempArtist);
			delete tempName;
			delete tempArtist;
	}

	inputFile.close();

	char answer1;
	char answer2;
	char answer3;
	
	songName *tempName = NULL;
	songArtist *tempArtist = NULL;
	songName *undoDelete = NULL;
	Playlist *tempPlaylist = NULL;
	bool undo = false;

	do {
		cout << "Choose an option:\na) Add\nb) Delete (by title)\nc) Search and display all song information\nd) Print" <<
			"\ne) Playlist\nf) Undo the last song deletion\ng) Efficiency of the last add/delete/search operation" <<
			"\nh) Load Factor/Collisions of the Hash Table\nq) Quit" << endl;
		cin >> answer1;
		cout << endl;
		cin.ignore(256, '\n');
		switch (answer1) {
		case 'a': // Add
			cout << "Enter the song's title." << endl;
			getline(cin, name);
			cout << "\nEnter the artist's name." << endl;
			getline(cin, artist);
			cout << "\nEnter the album name." << endl;
			getline(cin, album);
			cout << "\nEnter the genre." << endl;
			getline(cin, genre);
			addToLibrary(name, artist, album, genre, nameLibrary, artistLibrary);
			cout << endl;
			break;
		case 'b': // Delete
			cout << "Enter the title of a song to delete." << endl;
			getline(cin, name);
			cout << endl;
			tempName = new songName(name, " ", " ", " ");
			if (nameLibrary.searchItemExists(*tempName)) {
				*tempName = nameLibrary.searchItemGet(*tempName);
				undoDelete = new songName(tempName->getSongName(), tempName->getArtist(), tempName->getAlbum(), tempName->getGenre());
				undo = true;
				deleteFromLibrary(name, nameLibrary, artistLibrary);
				cout << *tempName << " deleted." << endl;
			}
			else {
				cout << name << " not found." << endl;
			}
			delete tempName;
			cout << endl;
			break;
		case 'c': // Search
			do {
				answer2 = '0';
				cout << "Choose a search option:\na) By Title (Hash)\nb) By Artist (BST)\nq) Quit" << endl;
				cin >> answer2;
				cout << endl;
				cin.ignore(256, '\n');
				switch (answer2) {
				case 'a': // By Title (Hash)
					cout << "Enter the title of a song to search." << endl;
					getline(cin, name);
					cout << endl;
					tempName = new songName(name, " ", " ", " ");
					if (nameLibrary.searchItemExists(*tempName)) {
						*tempName = nameLibrary.searchItemGet(*tempName);
						tempName->print();
						cout << endl;
					}
					else {
						cout << name << " not found." << endl;
					}
					delete tempName;
					cout << endl;
					break;
				case 'b': // By Artist (BST)
					cout << "Enter an artist's name to print out all of their songs." << endl;
					getline(cin, artist);
					cout << endl;
					tempArtist = new songArtist(" ", artist, " ", " ");
					if (artistLibrary.searchHelper(*tempArtist)) {
						artistLibrary.getTarget(*tempArtist);
					}
					else {
						cout << artist << " not found." << endl;
					}
					delete tempArtist;
					cout << endl;
					break;
				case 'q': // Quit
					break;
				default:
					cout << "You did not select an option" << endl << endl;
					break;
				}
			} while (answer2 != 'q');
			break;
		case 'd': // Print
			do {
				answer2 = '0';
				cout << "Choose a printing option:\na) Hash Sequence (by title)\nb) Key Sequence (by title)\nc) Key Sequence (by artist)\nd) Indented Tree (by artist)\nq) Quit" << endl;
				cin >> answer2;
				cout << endl;
				cin.ignore(256, '\n');
				switch (answer2) {
				case 'a': // Hash Sequence (by title)
					nameLibrary.displayHash();
					cout << endl;
					break;
				case 'b': // Key Sequence (by title)
					nameLibrary.displaySortedHash();
					cout << endl;
					break;
				case 'c': // Key Sequence (by artist)
					artistLibrary.printInOrder();
					cout << endl;
					break;
				case 'd': // Indented Tree (by artist)
					artistLibrary.printTree2D();
					cout << endl;
					break;
				case 'q': // Quit
					break;
				default:
					cout << "You did not select an option" << endl << endl;
					break;
				}
			} while (answer2 != 'q');
			break;
		case 'e': // Playlist
			do {
				answer2 = '0';
				cout << "Choose an option:\na) Add a playlist\nb) Delete a playlist\nc) Edit/Print a playlist\nd) Print all playlists\nq) Quit" << endl;
				cin >> answer2;
				cout << endl;
				cin.ignore(256, '\n');
				switch (answer2) {
				case 'a': //  Add a playlist
					cout << "Enter a name for this playlist." << endl;
					getline(cin, name);
					cout << endl;
					tempPlaylist = new Playlist(name);
					if (playlistLibrary.findDataLocation(*tempPlaylist) != -1) {
						cout << "Playlist " << name << " already exists." << endl << endl;
					}
					else {
						addToPlaylistLibrary(name, playlistLibrary);
					}
					break;
				case 'b': // Delete a playlist
					cout << "Enter the name of a playlist to delete." << endl;
					getline(cin, name);
					cout << endl;
					tempPlaylist = new Playlist(name);
					if (playlistLibrary.findDataLocation(*tempPlaylist) != -1) {
						deleteFromPlaylistLibrary(name, playlistLibrary);
						cout << name << " deleted." << endl;
					}
					else {
						cout << name << " not found." << endl;
					}
					delete tempPlaylist;
					cout << endl;
					break;
				case 'c': // Edit/Print a playlist
					cout << "Enter the name of the playlist you wish to edit/print" << endl;
					getline(cin, name);
					cout << endl;
					tempPlaylist = new Playlist(name);
					if (playlistLibrary.findDataLocation(*tempPlaylist) != -1) {
						*tempPlaylist = playlistLibrary.findData(*tempPlaylist);
					}
					if (playlistLibrary.findDataLocation(*tempPlaylist) != -1) {
						do {
							answer3 = '0';
							cout << "Choose an option:\na) Add to " << tempPlaylist->getName() << "\nb) Delete from " << tempPlaylist->getName()
								<< "\nc) Print " << tempPlaylist->getName() << "\nd) Organize " << tempPlaylist->getName() << "\nq) Quit" << endl;
							cin >> answer3;
							cout << endl;
							cin.ignore(256, '\n');
							switch (answer3) {
							case 'a': // Add to playlist
								cout << "Enter the name of a song to add to this playlist." << endl;
								getline(cin, name);
								cout << endl;
								tempName = new songName(name, " ", " ", " ");
								if (nameLibrary.searchItemExists(*tempName)) {
									*tempName = nameLibrary.searchItemGet(*tempName);
									tempPlaylist->appendNode(*tempName);
									playlistLibrary.editData(*tempPlaylist);
									cout << name << " added to " << tempPlaylist->getName() << endl;
								}
								else {
									cout << name << " not found." << endl;
								}
								delete tempName;
								cout << endl;
								break;
							case 'b': // Delete from playlist
								cout << "Enter the name of a song to delete from this playlist." << endl;
								getline(cin, name);
								cout << endl;
								tempName = new songName(name, " ", " ", " ");
								if (nameLibrary.searchItemExists(*tempName)) {
									if (playlistLibrary.findData(*tempPlaylist).findDataLocation(*tempName) != -1) {
										tempPlaylist->deleteAtPos(tempPlaylist->findDataLocation(*tempName));
										playlistLibrary.editData(*tempPlaylist);
										cout << name << " deleted from " << tempPlaylist->getName() << endl;
									}
									else {
										cout << name << " not found." << endl;
									}
								}
								else {
									cout << name << " not found." << endl;
								}
								delete tempName;
								cout << endl;
								break;
							case 'c': // Print playlist
								printPlaylistLibraryPlaylists(playlistLibrary, *tempPlaylist);
								cout << endl << endl;
								break;
							case 'd': // Re-Organize playlist
								break;
							case 'q': // Quit
								break;
							default:
								cout << "You did not select an option" << endl << endl;
								break;
							}
						} while (answer3 != 'q');
					}
					else {
						cout << name << " not found." << endl;
					}
					delete tempPlaylist;
					break;
				case 'd': // Print all playlists
					playlistLibrary.print();
					cout << endl;
					break;
				case 'q': // Quit
					break;
				default:
					cout << "You did not select an option" << endl << endl;
					break;
				}
			} while (answer2 != 'q');
			break;
		case 'f': // Undo Delete
			if (undo) {
				addToLibrary(undoDelete->getSongName(), undoDelete->getArtist(), undoDelete->getAlbum(), undoDelete->getGenre(), nameLibrary, artistLibrary);
				cout << *undoDelete << " restored." << endl;
				delete undoDelete;
				undo = false;
			}
			else {
				cout << "There is nothing to restore." << endl;
			}
			cout << endl;
			break;
		case 'g': // Efficiency
			do {
				answer2 = '0';
				cout << "Choose which efficiency you wish to see:\na) Hash\nb) BST\nq) Quit" << endl;
				cin >> answer2;
				cout << endl;
				cin.ignore(256, '\n');
				switch (answer2) {
				case 'a': // Hash
					cout << setprecision(2) << fixed << nameLibrary.getEfficiency() << "% Efficiency" << endl << endl;
					cout << endl;
					break;
				case 'b': // BST
					cout << setprecision(2) << fixed << artistLibrary.getEfficiency() << "% Efficiency" << endl << endl;
					cout << endl;
					break;
				case 'q': // Quit
					break;
				default:
					cout << "You did not select an option" << endl << endl;
					break;
				}
			} while (answer2 != 'q');
			break;
		case 'h': // Load Factor/Collisions
			do {
				answer2 = '0';
				cout << "Would you like to see the current Load Factor or Collisions?\na) Load Factor\nb) Collisions\nq) Quit" << endl;
				cin >> answer2;
				cout << endl;
				cin.ignore(256, '\n');
				switch (answer2) {
				case 'a':
					cout << setprecision(2) << fixed << nameLibrary.getLoadFactor() << "% Load Factor" << endl << endl;
					break;
				case 'b':
					cout << nameLibrary.getCollisions() << " Collisions" << endl << endl;
					break;
				case 'q':
					break;
				default:
					cout << "You did not select an option" << endl << endl;
					break;
				}
			} while (answer2 != 'q');
			break;
		case 'q': // Quit
			break;
		default:
			cout << "You did not select an option" << endl << endl;
			break;
		}
	} while (answer1 != 'q');

	system("pause");
	return 0;
}

int fileLength(ifstream &file)
{
	int lines = 0;
	string holder;
	if (file)
	{
		while (!file.eof())
		{
			getline(file, holder);
			lines++;
		}
	}
	return lines;
}

void addToLibrary(string name, string artist, string album, string genre, Hash<songName> &nameLibrary, BST<songArtist> &artistLibrary) {
	songName *tempName = new songName(name, artist, album, genre);
	songArtist *tempArtist = new songArtist(name, artist, album, genre);
	nameLibrary.insertItem(*tempName);
	artistLibrary.insert(*tempArtist);
	delete tempName;
	delete tempArtist;
}

void deleteFromLibrary(string name, Hash<songName> &nameLibrary, BST<songArtist> &artistLibrary) {
	songName *tempName = new songName(name, " ", " ", " ");
	*tempName = nameLibrary.searchItemGet(*tempName);
	songArtist *tempArtist = new songArtist(" ", tempName->getArtist(), " ", " ");
	nameLibrary.deleteItem(*tempName);
	artistLibrary.deleteVal(*tempArtist);
	delete tempName;
	delete tempArtist;
}

void addToPlaylistLibrary(string name, LinkedList<Playlist> &playlistLibrary) {
	Playlist *tempPlaylist = new Playlist(name);
	playlistLibrary.appendNode(*tempPlaylist);
	delete tempPlaylist;
}

void deleteFromPlaylistLibrary(string name, LinkedList<Playlist> &playlistLibrary) {
	Playlist *tempPlaylist = new Playlist(name);
	playlistLibrary.deleteAtPos(playlistLibrary.findDataLocation(*tempPlaylist));
	delete tempPlaylist;
}

void printPlaylistLibraryPlaylists(LinkedList<Playlist> &playlistLibrary, Playlist tempPlaylist) {
	cout << playlistLibrary.findData(tempPlaylist);
}