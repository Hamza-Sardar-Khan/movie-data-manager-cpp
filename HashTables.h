#pragma once
#include "DataStructures.h"

// This file contains the Hash Table implementations for Actors and Genres
// A Hash Table allows us to jump directly to the desired actor or genre in O(1) (instant) time.
// we use Chaining (Linked Lists) to handle collisions (when two keys hash to the same index).
// we use buckets of size 1000 for simplicity.

// ==========================================
//  HASH TABLE IMPLEMENTATION
// ==========================================

//  class GenreVertex
//    This is a node in the Genre Hash Table.
//
//    string name : The key
//    MovieNodeList* movies : A list of pointers to every movie of this genre.
//    GenreVertex* next : Used for Chaining (Collision Resolution). If two genres hash to the same index, they form a linked list at that index.

class GenreVertex {
public:
    string name;
    MovieNodeList* movies;
    GenreVertex* next; // For chaining in Hash Table

    GenreVertex(string n) {
        name = n;
        movies = new MovieNodeList();
        next = NULL;
    }
};

// class ActorHashTable
// Hash Table for Actors
//  static const int table_size : Size of the hash table buckets
//  ActorNode* table[table_size] : Array of pointers to ActorNode (the buckets)


class ActorHashTable {
    static const int table_size = 1000; // Size of the hash table buckets
    ActorNode* table[table_size];

	// Hash Function: Sum of ASCII values % table_size
    int hashFunction(string key) {
        int sum = 0;
        for (int i = 0; i < key.length(); i++) {
            sum += key[i];
        }
        return sum % table_size;
    }

public:
	// Constructor: Initialize all buckets to NULL
    ActorHashTable() {
        for (int i = 0; i < table_size; i++) {
            table[i] = NULL;
        }
    }

	// It inserts a mapping from actorName to the movie into the hash table.
	// If the actor already exists, it adds the movie to their list.
	// If the actor does not exist, it creates a new ActorNode and adds it to the table.
    void insert_actor_mapping(string actorName, MovieNode* movie) {
        int index = hashFunction(actorName);

        ActorNode* temp = table[index];
        while (temp != NULL) {
            if (temp->actor_name == actorName) {
                // Actor found, add movie to their list
                temp->movies->insert_movie(movie);
                return;
            }
            temp = temp->next;
        }

        // Actor not found, create new
        ActorNode* newActor = new ActorNode(actorName);
        newActor->movies->insert_movie(movie);

        // Insert at head of chain
        newActor->next = table[index];
        table[index] = newActor;
    }

	// It searches for an actor by name and returns a pointer to the ActorNode if found, else NULL.
	// This allows quick access to an actor's movie list.
    ActorNode* search_actor(string actorName) {
        int index = hashFunction(actorName);
        ActorNode* temp = table[index];
        while (temp != NULL) {
            if (temp->actor_name == actorName) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL;
    }
};  

// class GenreHashTable
// Hash Table for Genres
// static const int table_size : Size of the hash table buckets
// GenreVertex* table[table_size] : Array of pointers to GenreVertex (the buckets)

class GenreHashTable {
    static const int table_size = 1000; // Size of the hash table buckets
    GenreVertex* table[table_size];

	// Hash Function: Sum of ASCII values % table_size
    int hashFunction(string key) {
        int sum = 0;
        for (int i = 0; i < key.length(); i++) {
            sum += key[i];
        }
        return sum % table_size;
    }

public:
	// Constructor: Initialize all buckets to NULL
    GenreHashTable() {
        for (int i = 0; i < table_size; i++) {
            table[i] = NULL;
        }
    }

	// It inserts a mapping from genreName to the movie into the hash table.
	// If the genre already exists, it adds the movie to its list.
	// If the genre does not exist, it creates a new GenreVertex and adds it to the table.
    void insert_genre_mapping(string genreName, MovieNode* movie) {
        int index = hashFunction(genreName);

        GenreVertex* temp = table[index];
        while (temp != NULL) {
            if (temp->name == genreName) {
                temp->movies->insert_movie(movie);
                return;
            }
            temp = temp->next;
        }

        GenreVertex* newGenre = new GenreVertex(genreName);
        newGenre->movies->insert_movie(movie);

        newGenre->next = table[index];
        table[index] = newGenre;
    }

	// It searches for a genre by name and returns a pointer to the GenreVertex if found, else NULL.
	// This allows quick access to a genre's movie list.
    GenreVertex* search_genre(string genreName) {
        int index = hashFunction(genreName);
        GenreVertex* temp = table[index];
        while (temp != NULL) {
            if (temp->name == genreName) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL;
    }
};