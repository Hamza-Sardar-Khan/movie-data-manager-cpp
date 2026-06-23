#pragma once
#include "DataStructures.h"

// This file contains the Graph structures for explicit edge storage
// Each movie is a vertex, and edges connect movies that share actors or genres

// ==========================================
//  EDGE NODE CLASS
// ==========================================
// Represents a single edge in the adjacency list
// Stores the connected movie, the type of connection, and the shared value

class EdgeNode {
public:
    MovieNode* connectedMovie;  // The movie this edge connects to
    string connectionType;       // "Actor" or "Genre"
    string connectionValue;      // The shared actor name or genre name
    EdgeNode* next;              // Next edge in the adjacency list

    EdgeNode(MovieNode* movie, string type, string value) {
        connectedMovie = movie;
        connectionType = type;
        connectionValue = value;
        next = NULL;
    }
};

// ==========================================
//  ADJACENCY LIST CLASS
// ==========================================
// Stores all edges (connections) for a single movie vertex
// Implemented as a linked list of EdgeNodes

class AdjacencyList {
public:
    EdgeNode* head;
    int edgeCount;

    AdjacencyList() {
        head = NULL;
        edgeCount = 0;
    }

    // Add an edge to the adjacency list
    // Checks for duplicates to avoid redundant edges
    void addEdge(MovieNode* movie, string type, string value) {
        // Check for duplicate edge to the same movie
        EdgeNode* temp = head;
        while (temp != NULL) {
            if (temp->connectedMovie == movie) {
                return; // Edge already exists
            }
            temp = temp->next;
        }

        // Add new edge at head (O(1) insertion)
        EdgeNode* newEdge = new EdgeNode(movie, type, value);
        newEdge->next = head;
        head = newEdge;
        edgeCount++;
    }

    // Display all edges in the adjacency list
    void displayEdges() {
        EdgeNode* temp = head;
        int count = 0;
        while (temp != NULL && count < 20) { // Limit display to 20 edges
            cout << "  -> " << temp->connectedMovie->title
                << " (via " << temp->connectionType << ": "
                << temp->connectionValue << ")" << endl;
            temp = temp->next;
            count++;
        }
        if (edgeCount > 20) {
            cout << "  ... and " << (edgeCount - 20) << " more connections" << endl;
        }
    }

    // Get the number of edges
    int getEdgeCount() {
        return edgeCount;
    }

    // Check if an edge exists to a specific movie
    bool hasEdgeTo(MovieNode* movie) {
        EdgeNode* temp = head;
        while (temp != NULL) {
            if (temp->connectedMovie == movie) {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    // Destructor to free memory
    ~AdjacencyList() {
        EdgeNode* current = head;
        while (current != NULL) {
            EdgeNode* toDelete = current;
            current = current->next;
            delete toDelete;
        }
    }
};

// ==========================================
//  GRAPH VERTEX CLASS
// ==========================================
// Represents a vertex in the graph (a movie)
// Contains the movie data and its adjacency list

class GraphVertex {
public:
    MovieNode* movie;           // Pointer to the movie data
    AdjacencyList* edges;       // Adjacency list of connected movies
    GraphVertex* next;          // For hash table chaining

    GraphVertex(MovieNode* m) {
        movie = m;
        edges = new AdjacencyList();
        next = NULL;
    }

    // Display vertex information and its edges
    void displayVertex() {
        cout << "\n========================================" << endl;
        cout << "VERTEX: " << movie->title << endl;
        cout << "Total Connections: " << edges->getEdgeCount() << endl;
        cout << "----------------------------------------" << endl;
        edges->displayEdges();
        cout << "========================================" << endl;
    }

    ~GraphVertex() {
        delete edges;
    }
};