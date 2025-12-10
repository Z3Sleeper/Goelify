#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Node.h"

template <typename L>
class LinkedList {
protected:
	int length;
	Node<L> * head, *tail;
public:
	LinkedList();
	void appendNode(L x);
	void prependNode(L x);
	void addAtPos(int pos, L x);
	void addAfterNode(Node<L> a, L x);
	void deleteHead();
	void deleteTail();
	void deleteAtPos(int pos);
	void deleteList();
	L returnNodeData(int pos) const;
	int returnNumNodes() const;
	int findDataLocation(L x);
	L findData(L x);
	void editData(L x);
	void print();
};

template <typename L>
LinkedList<L>::LinkedList()
{
	head = nullptr;
	tail = nullptr;
	length = 0;
}

/*
This algorithm will add a new node to the top of the linked list
pre: a pointer of data type L
post:
return: nothing

*/
template <typename L>
void LinkedList<L>::appendNode(L x)
{
	Node<L> *temp = new Node<L>; //check
	temp->data = x;
	temp->next = nullptr;
	if (head == nullptr)
	{
		head = temp;
		tail = temp;
		temp = nullptr;
	}
	else
	{
		tail->next = temp;
		tail = temp;
	}
	length++;
}

/*
This algorithm will add a new node to the bottom of the linked list
pre: a pointer of data type L
post:
return: nothing

*/
template <typename L>
void LinkedList<L>::prependNode(L x)
{
	Node<L> *temp = new Node<L>;
	temp->data = x;
	temp->next = head;
	head = temp;
	if (tail == nullptr)
		tail = temp;
	length++;
}

/*
This algorithm will add a new node to desired position of the linked list
pre: a pointer of data type L, and an integer position 
post:
return: nothing

*/
template <typename L>
void LinkedList<L>::addAtPos(int pos, L x)
{
	if (pos <= 1)
		prependNode(x);
	else if (pos > length)
		appendNode(x);
	else
	{
		Node<L> *current = new Node<L>;
		Node<L> *previous = new Node<L>;
		Node<L> *temp = new Node<L>;
		previous = nullptr;
		current = head;
		for (int i = 1; i < pos; i++)
		{
			previous = current;
			current = current->next;
		}
		temp->data = x;
		previous->next = temp;
		temp->next = current;
		length++;
	}
}

/*
This algorithm will add a new node after another desired node
of the linked list
pre: a pointer of data type L, and another Node with same data type
post:
return: nothing

*/
template <typename L>
void LinkedList<L>::addAfterNode(Node<L> a, L x)
{
	Node<L> *temp = new Node<L>;
	temp->data = x;
	temp->next = a->next;
	a->next = temp;
	length++;
}

/*
This algorithm will delete the head of the linked list
post:
return: nothing

*/
template <typename L>
void LinkedList<L>::deleteHead()
{
	if (head != nullptr)
	{
		Node<L> *temp = new Node<L>;
		temp = head;
		head = head->next;
		delete temp;
		length--;
		if (length == 0)
			tail = nullptr;
	}
}

/*
This algorithm will delete the tail of the linked list
pre: 
post:
return: nothing

*/
template <typename L>
void LinkedList<L>::deleteTail()
{
	if (tail != nullptr)
	{
		Node<L> *current = new Node<L>;
		Node<L> *previous = new Node<L>;
		current = head;
		while (current->next != nullptr)
		{
			previous = current;
			current = current->next;
		}
		tail = previous;
		previous->next = nullptr;
		delete current;
		length--;
		if (length == 0)
			head = nullptr;
	}
}

/*
This algorithm will delete a node at a desired position
pre: integer value for position
post:
return: nothing

*/
template <typename L>
void LinkedList<L>::deleteAtPos(int pos)
{
	if (pos > length)
	{
		throw "Position out of scope.";
	}
	if (pos == 0)
		deleteHead();
	else if (pos == length)
		deleteTail();
	else
	{
		Node<L> *current = new Node<L>;
		Node<L> *previous = new Node<L>;
		current = head;
		for (int i = 0; i < pos; i++)
		{
			previous = current;
			current = current->next;
		}
		previous->next = current->next;
		delete current;
		length--;
	}
}

/*
This algorithm will delete the entire list
pre: 
post:
return: nothing

*/
template <typename L>
void LinkedList<L>::deleteList()
{
	while (length > 0)
	{
		deleteTail();
	}
}

/*
This algorithm will return a node at desired position
pre: an integer position
post:
return: a node at position "pos"

*/
template <typename L>
L LinkedList<L>::returnNodeData(int pos) const
{
	Node<L> *readOut = new Node<L>;
	readOut = head;
	for (int i = 0; i < pos; i++)
		readOut = readOut->next;
	return readOut->data;
}

/*
This algorithm will return the number of nodes in a linked list
pre: a pointer of data type L
post:
return: length of a linked list

*/
template <typename L>
int LinkedList<L>::returnNumNodes() const
{
	return length;
}

/*
This algorithm will return the location of a node
pre: a pointer of data type L
post:
return: an integer location for the desired node
		returns -1 if not found

*/
template <typename L>
int LinkedList<L>::findDataLocation(L x)
{
	Node<L> * current = new Node<L>;
	current = head;
	for (int i = 0; i < length; i++)
	{
		if (current->data == x)
			return i;
		current = current->next;
	}
	return -1;
}

/*
This algorithm will return a searched node's data
pre: data type L
post:
return: data of the target node
returns the search target if not found (use findDataLocation first)

*/
template <typename L>
L LinkedList<L>::findData(L x)
{
	Node<L> * current = new Node<L>;
	current = head;
	for (int i = 0; i < length; i++)
	{
		if (current->data == x)
			return current->data;
		current = current->next;
	}
	return x;
}

/*
This algorithm will change a node's data to the searched data
pre: data type L
post: target node data changed to match searched data
return: 

*/
template <typename L>
void LinkedList<L>::editData(L x)
{
	Node<L> * current = new Node<L>;
	current = head;
	for (int i = 0; i < length; i++)
	{
		if (current->data == x) {
			current->data = x;
			break;
		}
		current = current->next;
	}
}

/*
This algorithm prints the list in list order
pre:
post: printed list in list order

*/
template <typename L>
void LinkedList<L>::print()
{
	Node<L> *current = head;
	for (int i = 0; i < length; i++)
	{
		std::cout << current->data << std::endl;
		current = current->next;
	}
}

#endif