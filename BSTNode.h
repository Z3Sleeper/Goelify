#ifndef BSTNode_h
#define BSTNode_h
#include "Node.h"

template <typename T>
struct BSTNode :Node<T> {
	BSTNode<T> *left; //pointer to the left side of the node
	BSTNode<T> *right; //pointer to the right side of the node
	virtual ~BSTNode() {};
};

#endif 
