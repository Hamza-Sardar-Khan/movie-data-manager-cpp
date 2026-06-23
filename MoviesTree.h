#pragma once
#include "DataStructures.h"

// This file contains the Movies class implemented with an AVL tree

// Forward declaration for Graph
class Graph;

// class AVLNode
//	MovieNode* movie : Pointer to the actual data.
//	AVLNode* left, * right : Pointers to children.
//	int height : Crucial for AVL. It tracks how deep this branch is. We use this to calculate the "Balance Factor".

class AVLNode {
public:
	MovieNode* movie;
	AVLNode* left;
	AVLNode* right;
	int height;

	AVLNode(MovieNode* m) {
		movie = m;
		left = NULL;
		right = NULL;
		height = 1;
	}
};

//	class Movies (The Manager)
//	Movies class implemented with AVL - Tree instead of BST to ensure 0(logn)

// Helper Functions
//	height() : Returns the height of a node safely(handles NULL).
//	getBalance() : Calculates Height(Left) - Height(Right).
//		If result is 0, 1, or -1 : Balanced.
//		If > 1: Left heavy(needs Right Rotation).
//		If < -1 : Right heavy(needs Left Rotation).
//	max(int, int) : Utility to get maximum of two integers.
// inorderTraversal(AVLNode* node) : Helper function to perform inorder traversal (used in resetVisited).

// Rotations (rightRotate, leftRotate)
// 	Used to rebalance the tree after insertions/deletions.

// insert(MovieNode*) : Inserts a new movie into the AVL tree, rebalancing as necessary.
// deleteNode(string title) : Deletes a movie by title, rebalancing as necessary.
// search(string title) : Searches for a movie by title and returns a pointer to the MovieNode if found, else NULL.
// resetVisited() : Resets the visited flags for all movies in the tree (used for BFS in Graph).


class Movies {
	AVLNode* root;

	friend class Graph; // Allow Graph to access private members

	// Helper Functions
	int height(AVLNode* N) {
		if (N == NULL) {
			return 0;
		}
		return N->height;
	}

	int max(int a, int b) {
		if (a > b) {
			return a;
		}
		else {
			return b;
		}
	}

	int getBalance(AVLNode* N) {
		if (N == NULL) {
			return 0;
		}
		return height(N->left) - height(N->right);
	}

	// Rotations
	// Right Rotate
	AVLNode* rightRotate(AVLNode* y) {
		AVLNode* x = y->left;
		AVLNode* z = x->right;

		x->right = y;
		y->left = z;

		y->height = max(height(y->left), height(y->right)) + 1;
		x->height = max(height(x->left), height(x->right)) + 1;

		return x;
	}
	// Left Rotate
	AVLNode* leftRotate(AVLNode* x) {
		AVLNode* y = x->right;
		AVLNode* z = y->left;

		y->left = x;
		x->right = z;

		x->height = max(height(x->left), height(x->right)) + 1;
		y->height = max(height(y->left), height(y->right)) + 1;

		return y;
	}

	
	//	insert() (Recursive)
	//		Standard BST Insert :
	//			If New Title < Current Title : Go Left.
	//			If New Title > Current Title : Go Right.
	//		Update Height : After insertion, update the height of the current node.
	//		Check Balance : Calculate getBalance().
	//		Fix : If unbalanced, call the appropriate Rotation function.

	AVLNode* insert(AVLNode* node, MovieNode* movie) {
		// Perform the normal BST insertion
		if (node == NULL) {
			return new AVLNode(movie);
		}

		if (movie->title < node->movie->title) {
			node->left = insert(node->left, movie);
		}
		else if (movie->title > node->movie->title) {
			node->right = insert(node->right, movie);
		}
		else {
			// Equal keys are not allowed in BST
			return node;
		}

		// Update height of this ancestor node
		node->height = 1 + max(height(node->left), height(node->right));

		// Get the balance factor of this ancestor node to check whether
		// this node became unbalanced
		int balance = getBalance(node);

		// If this node becomes unbalanced, then there are 4 cases

		// Left Left Case
		if (balance > 1 && movie->title < node->left->movie->title) {
			return rightRotate(node);
		}

		// Right Right Case
		if (balance < -1 && movie->title > node->right->movie->title) {
			return leftRotate(node);
		}

		// Left Right Case
		if (balance > 1 && movie->title > node->left->movie->title) {
			node->left = leftRotate(node->left);
			return rightRotate(node);
		}

		// Right Left Case
		if (balance < -1 && movie->title < node->right->movie->title) {
			node->right = rightRotate(node->right);
			return leftRotate(node);
		}

		return node;
	}

	//	deleteNode() (Recursive)
	//	Find the Node : Go Left / Right until found.
	//	Delete :
	//	No Children : Just delete.
	//	One Child : Replace node with child.
	//	Two Children : Find the Inorder Successor(smallest node in the right subtree), copy its data, and delete that successor.
	//	Re - balance : Just like insertion, we check heights and rotate if necessary on the way back up

	AVLNode* deleteNode(AVLNode* root, string title) {
		// Standard BST delete
		if (root == NULL) return root;

		if (title < root->movie->title)
			root->left = deleteNode(root->left, title);
		else if (title > root->movie->title)
			root->right = deleteNode(root->right, title);
		else {
			// Node with only one child or no child
			if ((root->left == NULL) || (root->right == NULL)) {
				AVLNode* temp = root->left ? root->left : root->right;

				// No child case
				if (temp == NULL) {
					temp = root;
					root = NULL;
				}
				else // One child case
					*root = *temp; // Copy the contents of the non-empty child

				delete temp;
			}
			else {
				// Node with two children: Get the inorder successor (smallest in the right subtree)
				AVLNode* temp = root->right;
				while (temp->left != NULL) {
					temp = temp->left;
				}

				// Copy the inorder successor's data to this node
				root->movie = temp->movie;

				// Delete the inorder successor
				root->right = deleteNode(root->right, temp->movie->title);
			}
		}

		// If the tree had only one node then return
		if (root == NULL) return root;

		// Update height of the current node
		root->height = 1 + max(height(root->left), height(root->right));

		// Get the balance factor
		int balance = getBalance(root);

		// Balance the tree

		// Left Left Case
		if (balance > 1 && getBalance(root->left) >= 0)
			return rightRotate(root);

		// Left Right Case
		if (balance > 1 && getBalance(root->left) < 0) {
			root->left = leftRotate(root->left);
			return rightRotate(root);
		}

		// Right Right Case
		if (balance < -1 && getBalance(root->right) <= 0)
			return leftRotate(root);

		// Right Left Case
		if (balance < -1 && getBalance(root->right) > 0) {
			root->right = rightRotate(root->right);
			return leftRotate(root);
		}

		return root;
	}


	// In-order Traversal to display movies
	void inOrder(AVLNode* root) {
		if (root != NULL) {
			inOrder(root->left);
			root->movie->display_movie_node();
			inOrder(root->right);
		}
	}

	// Find a movie node by title recursively
	MovieNode* searchHelper(AVLNode* node, string title) {
		if (node == NULL) {
			return NULL;
		}
		if (title == node->movie->title) {
			return node->movie;
		}
		else if (title < node->movie->title) {
			return searchHelper(node->left, title);
		}
		else {
			return searchHelper(node->right, title);
		}
	}

	// Search by Year Helper (in-order Traversal)
	void searchByYearHelper(AVLNode* root, string year, int& count) {
		if (root == NULL || count >= 15) {
			return;
		}
		searchByYearHelper(root->left, year, count);
		if (root->movie->release_year == year) {
			count+=1;
			root->movie->display_movie_node();
		}
		searchByYearHelper(root->right, year, count);
	}

	// Search by Rating Helper (in-order Traversal)
	void searchByRatingHelper(AVLNode* root, float min, float max, int& count) {
		if (root == NULL || count >= 15) {
			return;
		}
		searchByRatingHelper(root->left, min, max, count);

		if (count >= 15) {
			return;
		}

		// Convert rating string to float for comparison
		float r = stof(root->movie->rating);
		if (r >= min && r <= max) {
			root->movie->display_movie_node();
			count += 1;
		}

		searchByRatingHelper(root->right, min, max, count);

		if (count >= 15) {
			return;
		}
	}

	// Helper to reset visited flags (recursive and pre-order traversal)
	void resetVisitedHelper(AVLNode* root) {
		// Base case
		if (root == NULL) return;
		// Reset current node
		root->movie->visited = false;
		root->movie->parent = NULL;
		// go  left
		resetVisitedHelper(root->left);
		// go right
		resetVisitedHelper(root->right);
	}

public:
	Movies() {
		root = NULL;
	}

	// Insert a movie into the AVL tree
	void insert(MovieNode* movie) {
		root = insert(root, movie);
	}

	// Delete a movie by title
	void remove(string title) {
		root = deleteNode(root, title);
		cout << "Operation Complete: If '" << title << "' existed, it has been removed." << endl;
	}

	// Display all movies in-order
	void display() {
		inOrder(root);
	}

	void display_n_movies(int n) {
		int count = 0;
		inOrder_n(root, n, count);
	}

	void inOrder_n(AVLNode* root, int n, int& count) {
		if (root != NULL && count < n) {
			inOrder_n(root->left, n, count);
			if (count < n) {
				root->movie->display_movie_node();
				count++;
			}
			inOrder_n(root->right, n, count);
		}
	}

	// Find a movie by title
	MovieNode* search(string title) {
		return searchHelper(root, title);
	}

	// Search by Year (Prints all movies from that year)
	void searchByYear(string year) {
		cout << "\n--- Movies from Year: " << year << " ---" << endl;
		int count = 0;
		searchByYearHelper(root, year, count);

		if (count == 0) {
			cout << "No movies found for the year " << year << "." << endl;
		}
		if (count == 15) {
			cout << "Displayed first 15 results only." << endl;
		}
	}

	// Search by Rating Range
	void searchByRating(float minRating, float maxRating) {
		cout << "\n--- Movies with Rating " << minRating << " - " << maxRating << " ---" << endl;
		int count = 0;
		searchByRatingHelper(root, minRating, maxRating, count);

		if (count == 0) {
			cout << "No movies found in the rating range " << minRating << " - " << maxRating << "." << endl;
		}
		if (count == 15) {
			cout << "Displayed first 15 results only." << endl;
		}
	}

	// Helper to reset visited flags
	void resetVisited() {
		resetVisitedHelper(root);
	}

	// Get root (for Graph access)
	AVLNode* getRoot() {
		return root;
	}
};