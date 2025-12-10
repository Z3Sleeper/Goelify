#ifndef SONG_h
#define SONG_h
#include <string>
#include <iostream>

class Song {
protected:
	std::string name;
	std::string artist;
	std::string album;
	std::string genre;
public:

	Song() {
		name = "";
		artist = "";
		album = "";
		genre = "";
	}

	Song(std::string song, std::string art, std::string alb, std::string gen) {
		name = song;
		artist = art;
		album = alb;
		genre = gen;
	}

	virtual ~Song() {};

	std::string getSongName() {
		return name;
	}

	std::string getArtist() {
		return artist;
	}

	std::string getAlbum() {
		return album;
	}

	std::string getGenre() {
		return genre;
	}

	friend std::ostream& operator<< (std::ostream &output, Song cSong) {
		return output << cSong.name << ", by " << cSong.artist;
	}

	void print() {
		std::cout << name << ", " << artist << ", " << album << ", " << genre;
	}
};

class songName : public Song {
public:
	songName():Song() {}
	songName(std::string song, std::string art, std::string alb, std::string gen):Song(song, art, alb, gen) {}
	virtual ~songName() {}
	// overload <
	friend bool operator < (songName left, songName right) {
		return left.name < right.name;
	}
	// overload >
	friend bool operator > (songName left, songName right) {
		return left.name > right.name;
	}
	// overload <=
	friend bool operator <= (songName left, songName right) {
		return left.name <= right.name;
	}
	// overload >=
	friend bool operator >= (songName left, songName right) {
		return left.name >= right.name;
	}
	// overload ==
	friend bool operator == (songName left, songName right) {
		return left.name == right.name;
	}
	// overload !=
	friend bool operator != (songName left, songName right) {
		return left.name != right.name;
	}

	friend int operator% (songName left, int right) {
		int x = 0;
		for (unsigned int i = 0; i < left.name.length(); i++) {
			x += left.name.at(i);
		}

		return (x % right);
	}

};

class songArtist : public Song {
public:
	songArtist():Song() {}
	songArtist(std::string song, std::string art, std::string alb, std::string gen) :Song(song, art, alb, gen) {}
	virtual ~songArtist() {}
	// overload <
	friend bool operator < (songArtist left, songArtist right) {
		return left.artist < right.artist;
	}
	// overload >
	friend bool operator > (songArtist left, songArtist right) {
		return left.artist > right.artist;
	}
	// overload <=
	friend bool operator <= (songArtist left, songArtist right) {
		return left.artist <= right.artist;
	}
	// overload >=
	friend bool operator >= (songArtist left, songArtist right) {
		return left.artist >= right.artist;
	}
	// overload ==
	friend bool operator == (songArtist left, songArtist right) {
		return left.artist == right.artist;
	}
	// overload !=
	friend bool operator != (songArtist left, songArtist right) {
		return left.artist != right.artist;
	}

	friend int operator% (songArtist left, int right) {
		int x = 0;
		for (unsigned int i = 0; i < left.artist.length(); i++) {
			x += left.artist.at(i);
		}

		return (x % right);
	}

};

#endif