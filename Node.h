#ifndef NODEADT_H
#define NODEADT_H

template<typename L>
struct Node {
	L data;			// object information
	Node<L> *next;	// pointer to the next node element
};

#endif