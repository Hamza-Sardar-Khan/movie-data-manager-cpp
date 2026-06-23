#pragma once
#include "MoviesTree.h"
#include "HashTables.h"
#include "Queue.h"
#include "GraphStructures.h"

// ==========================================
//  GRAPH CLASS
// ==========================================
// Graph implementation with stored vertices and edges
// Uses hash table for O(1) vertex lookup
// Edges are created between movies sharing actors or genres

class Graph {
    static const int table_size = 5000;
    GraphVertex* vertices[table_size];   // Hash table of vertices

    ActorHashTable* actorTable;          // Pointer to Actor Hash Table
    GenreHashTable* genreTable;          // Pointer to Genre Hash Table
    Movies* moviesTree;                  // Pointer to Movies AVL Tree

    int totalVertices;                   // Count of vertices
    int totalEdges;                      // Count of edges (each edge counted once)

    // Hash function for vertex
    int hashFunction(string key) {
        int sum = 0;
        for (int i = 0; i < key.length(); i++) {
            sum += key[i];
        }
        return sum % table_size;
    }

public:
    // Constructor: Initialize graph with pointers to data structures
    Graph(Movies* m, ActorHashTable* a, GenreHashTable* g) {
        moviesTree = m;
        actorTable = a;
        genreTable = g;
        totalVertices = 0;
        totalEdges = 0;

        // Initialize vertex hash table
        for (int i = 0; i < table_size; i++) {
            vertices[i] = NULL;
        }
    }

    // ==========================================
    //  VERTEX OPERATIONS
    // ==========================================

    // Add a vertex (movie) to the graph
    void addVertex(MovieNode* movie) {
        if (movie == NULL) return;

        int index = hashFunction(movie->title);

        // Check if vertex already exists
        GraphVertex* temp = vertices[index];
        while (temp != NULL) {
            if (temp->movie->title == movie->title) {
                return; // Already exists
            }
            temp = temp->next;
        }

        // Create new vertex and insert at head of chain
        GraphVertex* newVertex = new GraphVertex(movie);
        newVertex->next = vertices[index];
        vertices[index] = newVertex;
        totalVertices++;
    }

    // Get vertex by movie title
    GraphVertex* getVertex(string title) {
        int index = hashFunction(title);
        GraphVertex* temp = vertices[index];
        while (temp != NULL) {
            if (temp->movie->title == title) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL;
    }

    // ==========================================
    //  EDGE OPERATIONS
    // ==========================================

    // Add an edge between two movies (bidirectional)
    // type: "Actor" or "Genre"
    // value: the shared actor name or genre name
    void addEdge(MovieNode* movie1, MovieNode* movie2, string type, string value) {
        if (movie1 == NULL || movie2 == NULL) {
            return;
        }
        // No self-loops
        if (movie1 == movie2) {
            return; 
        }

        GraphVertex* v1 = getVertex(movie1->title);
        GraphVertex* v2 = getVertex(movie2->title);

        if (v1 != NULL && v2 != NULL) {
            // Check if edge already exists before adding
            bool edgeExists = v1->edges->hasEdgeTo(movie2);

            // Add bidirectional edges
            v1->edges->addEdge(movie2, type, value);
            v2->edges->addEdge(movie1, type, value);

            // Only count new edges
            if (!edgeExists) {
                totalEdges++;
            }
        }
    }

    // ==========================================
    //  GRAPH CONSTRUCTION
    // ==========================================

    // Helper: Add vertices from AVL tree using in-order traversal
    void addVerticesFromTree(AVLNode* node) {
        if (node == NULL) return;

        addVerticesFromTree(node->left);
        addVertex(node->movie);
        addVerticesFromTree(node->right);
    }

// Main function to build all graph edges
// This should be called after all data is loaded
// Main function to build all graph edges
// DESIGN: 
//   1. Actor-based edges: Always created (actors appear in few movies)
//   2. Genre-based edges: Only created if NO actor connection exists
//      This avoids redundancy and reduces edge explosion.
    void buildEdges() {
        cout << "\n========================================" << endl;
        cout << "  BUILDING GRAPH STRUCTURE" << endl;
        cout << "========================================" << endl;
        cout << "  Design: Explicit Edges with Optimization" << endl;
        cout << "  - Actor edges: Always created" << endl;
        cout << "  - Genre edges: Only if no actor connection" << endl;
        cout << "----------------------------------------" << endl;

        // Build ALL actor-based edges
        cout << "  Step 1: Building actor-based edges..." << endl;
        int actorEdges = 0;

        for (int i = 0; i < table_size; i++) {
            GraphVertex* vertex = vertices[i];
            while (vertex != NULL) {
                MovieNode* currentMovie = vertex->movie;

                // For each actor in this movie
                ActorNode* localActor = currentMovie->actors->head;
                while (localActor != NULL) {
                    // Get the global actor from hash table
                    ActorNode* globalActor = actorTable->search_actor(localActor->actor_name);

                    if (globalActor != NULL) {
                        // Connect this movie to all other movies by this actor
                        MovieLinkNode* movieLink = globalActor->movies->head;
                        while (movieLink != NULL) {
                            if (movieLink->movieData != currentMovie) {
                                // Check if edge doesn't exist yet
                                if (!vertex->edges->hasEdgeTo(movieLink->movieData)) {
                                    addEdge(currentMovie, movieLink->movieData, "Actor", localActor->actor_name);
                                    actorEdges++;
                                }
                            }
                            movieLink = movieLink->next;
                        }
                    }
                    localActor = localActor->next;
                }
                vertex = vertex->next;
            }
        }
        cout << "    Actor-based edges created: " << actorEdges << endl;


        // Build genre-based edges ONLY if NO actor connection exists

        cout << "  Step 2: Building genre-based edges ..." << endl;
        int genreEdges = 0;
        const int max_edges = 10; // Limit to prevent explosion for large genres

        for (int i = 0; i < table_size; i++) {
			GraphVertex* vertex = vertices[i]; // For each vertex in this bucket
            while (vertex != NULL) {
                MovieNode* currentMovie = vertex->movie;
                int movieGenreEdges = 0;

                // For each genre in this movie
                GenreNode* localGenre = currentMovie->genre->head;
                while (localGenre != NULL && movieGenreEdges < max_edges) {
                    // Get the global genre from hash table
                    GenreVertex* globalGenre = genreTable->search_genre(localGenre->genre);

                    if (globalGenre != NULL) {
                        // Find other movies in this genre
                        MovieLinkNode* movieLink = globalGenre->movies->head;

                        while (movieLink != NULL && movieGenreEdges < max_edges) {
                            if (movieLink->movieData != currentMovie) {
                                // KEY OPTIMIZATION: Only add genre edge if NO actor connection exists
                                if (!vertex->edges->hasEdgeTo(movieLink->movieData)) {
                                    addEdge(currentMovie, movieLink->movieData, "Genre", localGenre->genre);
                                    genreEdges++;
                                    movieGenreEdges++;
                                }
                            }
                            movieLink = movieLink->next;
                        }
                    }
                    localGenre = localGenre->next;
                }
                vertex = vertex->next;
            }

            // Progress indicator every 1000 buckets
            if (i % 1000 == 0 && i > 0) {
                cout << "    Progress: " << (i * 100 / table_size) << "% complete..." << endl;
            }
        }
        cout << "    Genre-based edges created: " << genreEdges << endl;

        cout << "\n" << endl;
        cout << "  GRAPH CONSTRUCTION COMPLETE!" << endl;
        cout << "  Total Vertices: " << totalVertices << endl;
        cout << "  Total Edges: " << totalEdges << endl;
        cout << "    - Actor-based: " << actorEdges << endl;
        cout << "    - Genre-based: " << genreEdges << endl;
        cout << "----------------------------------------" << endl;
    }

    // ==========================================
    //  GRAPH INFORMATION
    // ==========================================

    // Display graph statistics
    void displayGraphStats() {
        cout << "\n" << endl;
        cout << "   GRAPH STATISTICS" << endl;
        cout << "Total Vertices (Movies): " << totalVertices << endl;
        cout << "Total Edges (Connections): " << totalEdges << endl;
        cout << "\n" << endl;
    }

    // Display connections for a specific movie
    void displayMovieConnections(string title) {
        GraphVertex* v = getVertex(title);
        if (v == NULL) {
            cout << "Movie '" << title << "' not found in graph!" << endl;
            return;
        }
        v->displayVertex();
    }

    // ==========================================
    //  RECOMMENDATION SYSTEM (BFS)
    // ==========================================
    // Given a movie title, recommend similar movies based on stored edges
    // Uses BFS traversal on the explicit graph structure

    void recommend_movies(string movieTitle) {
        // Find the starting vertex
        GraphVertex* startVertex = getVertex(movieTitle);
        if (startVertex == NULL) {
            cout << "Movie '" << movieTitle << "' not found!" << endl;
            return;
        }

        // Reset visited flags for all movies
        moviesTree->resetVisited();

        // BFS Initialization
        Queue q;
        q.enqueue(startVertex->movie);
        startVertex->movie->visited = true;

        cout << "\n========================================" << endl;
        cout << "  RECOMMENDATIONS FOR: " << startVertex->movie->title << endl;
        cout << "========================================" << endl;

        int count = 0;
        int level = 0;
        int currentLevelCount = 1;
        int nextLevelCount = 0;

        while (!q.isEmpty() && count < 10) {
            MovieNode* current = q.dequeue();
            currentLevelCount--;

            // Print recommendation (skip the starting movie itself)
            if (current != startVertex->movie) {
                cout << count + 1 << ". " << current->title
                    << " | Rating: " << current->rating
                    << " | Year: " << current->release_year << endl;
                count++;
            }

            // Get the vertex for the current movie
            GraphVertex* currentVertex = getVertex(current->title);
            if (currentVertex != NULL) {
                // Traverse stored edges (adjacency list)
                EdgeNode* edge = currentVertex->edges->head;
                while (edge != NULL) {
                    if (!edge->connectedMovie->visited) {
                        edge->connectedMovie->visited = true;
                        q.enqueue(edge->connectedMovie);
                        nextLevelCount++;
                    }
                    edge = edge->next;
                }
            }

            // Track BFS levels
            if (currentLevelCount == 0) {
                level++;
                currentLevelCount = nextLevelCount;
                nextLevelCount = 0;
            }
        }

        if (count == 0) {
            cout << "No recommendations found for this movie." << endl;
        }

        cout << "========================================\n" << endl;
    }

    void smart_recommendations(string movieTitle) {
        // Find the starting movie
        MovieNode* startingNode = moviesTree->search(movieTitle);
        if (startingNode == NULL) {
            cout << "Movie '" << movieTitle << "' not found!" << endl;
            return;
        }

        // Reset visited flags
        moviesTree->resetVisited();

        // BFS Initialization
        Queue q;
        q.enqueue(startingNode);
        startingNode->visited = true;

        cout << "\n--- Recommendations because you watched '" << startingNode->title << "' ---" << endl;
        int count = 0;

        while (!q.isEmpty()) {
            MovieNode* current = q.dequeue();

            // Print recommendation (skip the start movie itself)
            if (current != startingNode) {
                cout << count + 1 << ". " << current->title
                    << " | Rating: " << current->rating
                    << " | Year: " << current->release_year << endl;
                count++;
            }
            if (count >= 10) break; // Limit to 10 recommendations

            // Find Neighbors via ACTORS
            // For each actor in the current movie, find other movies they acted in
            // local Actor means the actor list in the current movie
            // global Actor means the single actor from the hash table

            ActorNode* localActor = current->actors->head; // Local actor list in current movie

            while (localActor != NULL) {
                ActorNode* globalActor = actorTable->search_actor(localActor->actor_name); // actor from hash table

                if (globalActor != NULL) {
                    MovieLinkNode* movieLink = globalActor->movies->head; // Movies acted by this actor

                    while (movieLink != NULL) {

                        MovieNode* neighbor = movieLink->movieData; // Neighbor movie

                        if (!neighbor->visited) {
                            neighbor->visited = true; // Mark as visited
                            q.enqueue(neighbor); // Enqueue unvisited neighbor (movie)
                        }

                        movieLink = movieLink->next; // Next movie link
                    }
                }
                localActor = localActor->next; // Next local actor
            }

            // Find Neighbors via GENRES
            // For each genre in the current movie, find other movies in that genre
            // local Genre means the genre list in the current movie
            // global Genre means the single genre from the hash table

            GenreNode* localGenre = current->genre->head; // Local genre list in current movie

            while (localGenre != NULL) {

                GenreVertex* globalGenre = genreTable->search_genre(localGenre->genre); // genre from hash table

                if (globalGenre != NULL) {

                    MovieLinkNode* movieLink = globalGenre->movies->head; // Movies in this genre

                    while (movieLink != NULL) {
                        MovieNode* neighbor = movieLink->movieData; // Neighbor movie

                        if (!neighbor->visited) {
                            neighbor->visited = true; // Mark as visited
                            q.enqueue(neighbor); // Enqueue unvisited neighbor (movie)
                        }

                        movieLink = movieLink->next; // Next movie link
                    }
                }
                localGenre = localGenre->next; // Next local genre
            }
        }
    }

    // ==========================================
    //  SHORTEST PATH
    // ==========================================
    // Find the shortest path between two movies via shared attributes
    // Uses BFS and parent pointers for path reconstruction

    void find_shortest_path(string title1, string title2) {
        // Find start and end vertices
        GraphVertex* startVertex = getVertex(title1);
        GraphVertex* endVertex = getVertex(title2);

        if (startVertex == NULL) {
            cout << "Start movie '" << title1 << "' not found!" << endl;
            return;
        }
        if (endVertex == NULL) {
            cout << "Target movie '" << title2 << "' not found!" << endl;
            return;
        }

        // Reset visited flags and parent pointers
        moviesTree->resetVisited();

        // BFS Initialization
        Queue q;
        q.enqueue(startVertex->movie);
        startVertex->movie->visited = true;
        startVertex->movie->parent = NULL;

        bool found = false;

        while (!q.isEmpty()) {
            MovieNode* current = q.dequeue();

            // Check if we reached the target
            if (current == endVertex->movie) {
                found = true;
                break;
            }

            // Get the vertex for current movie
            GraphVertex* currentVertex = getVertex(current->title);
            if (currentVertex != NULL) {
                // Traverse stored edges
                EdgeNode* edge = currentVertex->edges->head;
                while (edge != NULL) {
                    if (!edge->connectedMovie->visited) {
                        edge->connectedMovie->visited = true;
                        edge->connectedMovie->parent = current;
                        q.enqueue(edge->connectedMovie);
                    }
                    edge = edge->next;
                }
            }
        }

        // Print result
        cout << "\n========================================" << endl;
        cout << "  SHORTEST PATH" << endl;
        cout << "  From: " << title1 << endl;
        cout << "  To:   " << title2 << endl;
        cout << "========================================" << endl;

        if (found) {
            cout << "Path found!" << endl;
            cout << "----------------------------------------" << endl;
            printPath(endVertex->movie);
        }
        else {
            cout << "No connection found between these movies." << endl;
            cout << "----------------------------------------" << endl;

        }
    }

    // Helper function to print path with connection details
    void printPath(MovieNode* node) {
        if (node == NULL) return;

        // Recursively print path from start
        if (node->parent != NULL) {
            printPath(node->parent);

            // Find and print the connection type between parent and current
            GraphVertex* parentVertex = getVertex(node->parent->title);
            if (parentVertex != NULL) {
                EdgeNode* edge = parentVertex->edges->head;
                while (edge != NULL) {
                    if (edge->connectedMovie == node) {
                        cout << "    |" << endl;
                        cout << "    | (via " << edge->connectionType << ": " << edge->connectionValue << ")" << endl;
                        cout << "    v" << endl;
                        break;
                    }
                    edge = edge->next;
                }
            }
        }

        cout << "[" << node->title << "]" << endl;
    }
};