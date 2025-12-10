#ifndef PLAYLIST_h
#define PLAYLIST_h
#include "LinkedList.h"
#include "SONG.h"
#include <string>
#include <iostream>
#include <fstream>

// basically a LinkedList with a unique name attribute
class Playlist : public LinkedList<songName> {
private:
	// name of playlist
	std::string name;
public:
	// default constructor
	Playlist() {}
	// const
	Playlist(std::string n) {
		name = n;
	}
	// destructor
	virtual ~Playlist() {}
	void setName(std::string n) {
		name = n;
	}
	std::string getName() {
		return name;
	}
	// -------------------------------------------------------------
	// overload operators section
	// Used if we are sorting the collection of playlists
	// -------------------------------------------------------------

	// overload <
	friend bool operator < (Playlist &left, Playlist &right) {
		return left.name < right.name;
	}
	// overload >
	friend bool operator > (Playlist &left, Playlist &right) {
		return left.name > right.name;
	}
	// overload <=
	friend bool operator <= (Playlist &left, Playlist &right) {
		return left.name <= right.name;
	}
	// overload >=
	friend bool operator >= (Playlist &left, Playlist &right) {
		return left.name >= right.name;
	}
	// overload ==
	friend bool operator == (Playlist &left, Playlist &right) {
		return left.name == right.name;
	}
	// overload !=
	friend bool operator != (Playlist &left, Playlist &right) {
		return left.name != right.name;
	}

	/******************************************************************
	This function prints the Playlist name to console and file.
	*******************************************************************/
	friend std::ostream& operator<< (std::ostream &output, Playlist pl) {
		output << "Playlist: " << pl.name;
		for (int i = 0; i < pl.returnNumNodes(); i++) {
			output << std::endl << " - " << pl.returnNodeData(i);
		}
		return output;
	}
};

#endif /* PLAYLIST_h */
