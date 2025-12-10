#ifndef HASH_h
#define HASH_h

#include "LinkedList.h"

template <typename T>
class Hash
{
	int buckets;			// Number of buckets 
	LinkedList<T> *table;	// Pointer to an array containing buckets of linked lists 
	double comparisons;		// Number of comparisons for the last operation
	double items;			// Number of items in the hash
	int collisions;			// Collisions (number of collisions)
	double efficiency;		// Efficiency of the last operation (((comparisons/items) - 1) * 100)
public:
	Hash(int V);					// Constructor
	virtual ~Hash();				// Virtual Destructor
	int hashFunction(T key);		// Function to determine bucket location
	void insertItem(T key);			// Insert to hash
	void deleteItem(T key);			// Delete from hash
	bool searchItemExists(T key);	// Search if an item exists (returns a bool, use before searchItemGet)
	T searchItemGet(T key);			// Search for an item and return it (use to pass the data)
	void displayHash();				// Displays the hash in hash sequence
	void displaySortedHash();		// Displays the hash sorted

	// Returns current efficiency (as a %, be sure to use a % symbol after the number to show this)
	double getEfficiency() {
		return efficiency;
	}
	// Returns current load factor (affected by delete) (as a %, be sure to use a % symbol after the number to show this)
	double getLoadFactor() {
		return (items / buckets) * 100;
	}
	// Returns total number of collisions (unaffected by delete)
	int getCollisions() {
		return collisions;
	}
};

/*************************************************************************
Constructor

Pre: V is number of buckets
Post:	buckets = V
		table = dynamically allocated linked list array of buckets
		comparisons, items and collisions all set to 0
*************************************************************************/
template <typename T>
Hash<T>::Hash(int V) {
	buckets = V;
	table = new LinkedList<T>[buckets];
	comparisons = 0.0;
	items = 0.0;
	collisions = 0;
	efficiency = 0.0;
}

// Virtual Destructor
template <typename T>
Hash<T>::~Hash() {
	delete table;
}

/*************************************************************************
This function assigns an index to a key

Key % # of buckets

Pre: key
Post: return index
*************************************************************************/
template <typename T>
int Hash<T>::hashFunction(T key) {
	return (key % buckets);
}

/*************************************************************************
This function inserts a key to the hash table

Hash index assigned by calling hashFunction with key
	Add current number of nodes in the indexed list to collisions
Key inserted into the indexed linked list array at the end of the list
Set efficiency to 100
Increment items by 1

Pre: key = item to be inserted
Post: key inserted into the indexed linked list array at the end of the list
*************************************************************************/
template <typename T>
void Hash<T>::insertItem(T key) {
	int index = hashFunction(key);
	collisions += table[index].returnNumNodes();
	table[index].appendNode(key);
	efficiency = 100;
	items++;
}

/*************************************************************************
This function deletes a key from the hash table

Hash index found by calling hashFunction with key
Set comparisons to 0
Indexed linked list searched from start to end for key
	Increment comparisons by 1 on each pass
If a node matching the key is found, it is deleted from the hash table
	Set efficiency (((comparisons/items) - 1) * 100)
	Decriment items by 1
Else nothing happens (recommend using searchItemExists first to avoid this)

Pre: key = item being searched for deletion
Post: node matching key is deleted
*************************************************************************/
template <typename T>
void Hash<T>::deleteItem(T key) {
	// get the hash index of key 
	int index = hashFunction(key);
	comparisons = 0;

	// find the key in (inex)th list 
	for (int i = 0; i < table[index].returnNumNodes(); i++) {
		comparisons++;

		// if key is found in hash table, remove it
		if (key == table[index].returnNodeData(i)) {
			table[index].deleteAtPos(i);
			efficiency = ((comparisons / items) - 1) * -100;
			items--;
			break;
		}
	}
}

/*************************************************************************
This function searches for an item to see if it exists in the hash

Hash index found by calling hashFunction with key
Indexed linked list searched from start to end for key
If a node matching the key is found, return true
Else return false

Pre: key = item being searched for
Post: return true/false
*************************************************************************/
template <typename T>
bool Hash<T>::searchItemExists(T key) {
	// get the hash index of key 
	int index = hashFunction(key);

	// find the key in (inex)th list 
	for (int i = 0; i < table[index].returnNumNodes(); i++) {

		// if key is found in hash table, remove it
		if (key == table[index].returnNodeData(i)) {
			return true;
		}
	}
	return false;
}

/*************************************************************************
This function searches for an item to see if it exists in the hash

Hash index found by calling hashFunction with key
Set comparisons to 0
Indexed linked list searched from start to end for key
	Increment comparisons by 1 on each pass
If a node matching the key is found, return it
	Set efficiency (((comparisons/items) - 1) * 100)
Else return key (recommend using searchItemExists first to avoid this)

Pre: key = item being searched for
Post: return node matching key
*************************************************************************/
template <typename T>
T Hash<T>::searchItemGet(T key) {
	// get the hash index of key 
	int index = hashFunction(key);
	comparisons = 0;

	// find the key in (inex)th list
	for (int i = 0; i < table[index].returnNumNodes(); i++) {
		comparisons++;

		// if key is found in hash table, remove it
		if (key == table[index].returnNodeData(i)) {
			efficiency = ((comparisons / items) - 1) * -100;
			return table[index].returnNodeData(i);
		}
	}
	return key;
}

/*************************************************************************
This function displays the hash in hash sequence

Print in order of:
	First bucket to last bucket
		First node in the list to last in the list

Format:
(Bucket #1) --> (node) --> (node) --> etc.
(Bucket #2) --> (node) --> (node) --> etc.
(Bucket #3) --> (node) --> (node) --> etc.
etc.

Pre:
Post: hash printed in hash sequence
*************************************************************************/
template <typename T>
void Hash<T>::displayHash() {
	for (int i = 0; i < buckets; i++) {
		cout << i;
		for (int j = 0; j < table[i].returnNumNodes(); j++) {
			cout << " --> " << table[i].returnNodeData(j);
		}
		cout << endl;
	}
}

/*************************************************************************
This function displays the hash in key sequence

Create a dynamically allocated array with size equal to items in hash
Load all items in the hash into the array
Sort the array using Insertion Sort
Print the array

Pre:
Post: hash printed in key sequence
*************************************************************************/
template <typename T>
void Hash<T>::displaySortedHash() {
	T *x = new T[items];
	int a = 0;
	for (int i = 0; i < buckets; i++) {
		for (int j = 0; j < table[i].returnNumNodes(); j++) {
			if (table[i].returnNumNodes() > 0) {
				x[a] = table[i].returnNodeData(j);
				a++;
			}
		}
	}

	// Insertion Sort

	int i;
	T key;
	int j;

	for (i = 1; i < items; i++)
	{
		key = x[i];
		j = i - 1;

		while (j >= 0 && x[j] > key)
		{
			x[j + 1] = x[j];
			j = j - 1;
		}
		x[j + 1] = key;
	}

	// Print

	for (i = 0; i < items; i++) {
		cout << i+1 << ": " << x[i] << endl;
	}

	delete[] x;
}

#endif