#include "DataCleaningParsing.h"
#include "Graph.h"

// ==========================================
//  MAIN MENU SYSTEM
// ==========================================
void displayMenu() {
    cout << "\n========================================" << endl;
    cout << "      IMDb MOVIE DATA MANAGER           " << endl;
    cout << "========================================" << endl;
    cout << "1.  Search Movie by Title" << endl;
    cout << "2.  Search Movies by Genre" << endl;
    cout << "3.  Search Movies by Actor" << endl;
    cout << "4.  Search Movies by Year" << endl;
    cout << "5.  Search Movies by Rating Range" << endl;
    cout << "6.  Get Movie Recommendations " << endl;
    cout << "7.  Get Movie Recommendations (Smart)" << endl;
    cout << "8.  Find Shortest Path between Movies" << endl;
    cout << "9.  Find Co-Actors of an Actor" << endl;
    cout << "10. View Movie Connections (Graph Edges)" << endl;
    cout << "11. Display Graph Statistics" << endl;
    cout << "12. Update Movie Information" << endl;
    cout << "13. Delete a Movie" << endl;
    cout << "0.  Exit" << endl;
    cout << "========================================" << endl;
    cout << "Enter your choice: ";
}

int main() {
    Movies movies;                  // AVL Tree for Movies
    ActorHashTable actorTable;      // Actor Hash Table
    GenreHashTable genreTable;      // Genre Hash Table

    // Step 1: Clean the Data
    cout << "========================================" << endl;
    cout << "  Cleaning Data" << endl;
    cout << "========================================" << endl;
    cleanAndSaveDataset("movie_metadata.csv", "cleaned_movies.csv");

    // Step 2: Load the Cleaned Data
    cout << "\n========================================" << endl;
    cout << "  Loading Data into Structures" << endl;
    cout << "========================================" << endl;
    parseCSV("cleaned_movies.csv", movies, actorTable, genreTable);

    // Step 3: Create Graph and Build Edges
    cout << "\n========================================" << endl;
    cout << "  Building Graph" << endl;
    cout << "========================================" << endl;
    Graph movieGraph(&movies, &actorTable, &genreTable);

    // Add all movies as vertices to the graph
    cout << "  Adding vertices from movie tree..." << endl;
    movieGraph.addVerticesFromTree(movies.getRoot());

    // Build all edges (this is the key step!)
    movieGraph.buildEdges();

    // Display graph statistics
    movieGraph.displayGraphStats();

    cout << "\n========================================" << endl;
    cout << "  Launching Menu" << endl;
    cout << "========================================" << endl;

    int choice;
    string input, input2;
    float minR, maxR;

    do {
        displayMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
        }
        cin.ignore(); // Clear newline buffer

        switch (choice) {
        case 1: // Search Title
            cout << "Enter Movie Title: ";
            getline(cin, input);
            {
                MovieNode* result = movies.search(input);
                if (result) result->display_movie_node();
                else cout << "Movie not found." << endl;
            }
            break;

        case 2: // Search Genre
            cout << "Enter Genre (e.g., Action): ";
            getline(cin, input);
            {
                GenreVertex* result = genreTable.search_genre(input);
                if (result) {
                    cout << "Movies in genre '" << input << "':" << endl;
                    result->movies->display_movies();
                }
                else cout << "Genre not found." << endl;
            }
            break;

        case 3: // Search Actor
            cout << "Enter Actor Name: ";
            getline(cin, input);
            {
                ActorNode* result = actorTable.search_actor(input);
                if (result) {
                    cout << "Movies with " << input << ":" << endl;
                    result->movies->display_movies();
                }
                else cout << "Actor not found." << endl;
            }
            break;

        case 4: // Search Year
            cout << "Enter Year (e.g., 2010): ";
            getline(cin, input);
            movies.searchByYear(input);
            break;

        case 5: // Search Rating
            cout << "Enter Min Rating: ";
            cin >> minR;
            cout << "Enter Max Rating: ";
            cin >> maxR;
            movies.searchByRating(minR, maxR);
            break;

        case 6: // BFS Recommendations
            cout << "Enter a movie you watched: ";
            getline(cin, input);
            movieGraph.recommend_movies(input);
            break;

        case 7: // Smart Recommendations
            cout << "Enter a movie you watched: ";
            getline(cin, input);
            movieGraph.smart_recommendations(input);
            break;

        case 8: // Shortest Path
            cout << "Enter Start Movie: ";
            getline(cin, input);
            cout << "Enter Target Movie: ";
            getline(cin, input2);
            movieGraph.find_shortest_path(input, input2);
            break;

        case 9: // Co-Actors
            cout << "Enter Actor Name: ";
            getline(cin, input);
            {
                ActorNode* result = actorTable.search_actor(input);
                if (result) {
                    cout << "Co-Actors of " << input << ":" << endl;
                    result->display_co_actors();
                }
                else cout << "Actor not found." << endl;
            }
            break;

        case 10: // View Movie Connections
            cout << "Enter Movie Title to see connections: ";
            getline(cin, input);
            movieGraph.displayMovieConnections(input);
            break;

        case 11: // Graph Statistics
            movieGraph.displayGraphStats();
            break;

        case 12: // Update Movie
            cout << "Enter Movie Title to Update: ";
            getline(cin, input);
            {
                MovieNode* result = movies.search(input);
                if (result) {
                    result->display_movie_node();
                    result->update_movie_information();
                    cout << "Update Complete!" << endl;
                    result->display_movie_node();
                }
                else cout << "Movie not found." << endl;
            }
            break;

        case 13: // Delete Movie
            cout << "Enter Movie Title to Delete: ";
            getline(cin, input);
            movies.remove(input);
            break;

        case 0:
            cout << "Exiting...  Thank you!" << endl;
            break;

        default:
            cout << "Invalid choice. Please try again." << endl;
        }

    } while (choice != 0);

    return 0;
}