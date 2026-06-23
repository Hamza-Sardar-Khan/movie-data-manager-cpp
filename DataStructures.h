#pragma once
#include<iostream>
#include<string>
using namespace std;


// This file contains the basic Data Structures used in the project

class MovieNode; // Forward declaration

//class GenreNode
//	Purpose : Represents a single genre(e.g., "Action") inside a specific movie's list of genres.
//
//	Attributes :
//		string genre : Stores the name of the genre.
//		GenreNode * next : Pointer to the next genre in the list(Linked List structure).
//		Functions :
//		Constructor : Initializes the name and sets next to NULL.
//		display_genre_node() : Prints the genre name followed by a separator(| ).

class GenreNode {
public:
	string genre;
	GenreNode* next;

	GenreNode(string genre_) {
		genre = genre_;
		next = NULL;
	}

	void display_genre_node() {
		cout << genre << " | ";
	}
};


//	class GenreList
//	Purpose : A Linked List that manages all the GenreNodes for a single movie.
//
//	Attributes :
//		GenreNode * head : Points to the first genre in the list.
//	Functions :
//		insert_genre(string) : Adds a new genre to the end of the list. It includes a check to prevent duplicates (e.g., if "Action" is already there, it won't add it again).
//		remove_genre(string) : Finds a genre by name and deletes it from the list (re-linking the previous node to the next one).
//		display_genres() : Traverses the list and prints all genres.

class GenreList {
public:
	GenreNode* head;

	GenreList() {
		head = NULL;
	}

	void insert_genre(string genre_) {
		//insertion at Head
		if (head == NULL) {
			head = new GenreNode(genre_);
			return;
		}

		//Else insertion at Tail or the Last Node
		GenreNode* temp = head;
		while (temp->next) {

			//Checking if there is a movie already in the List
			if (genre_ == temp->genre) {
				cout << "Genre already exists !" << endl;
				return;
			}

			temp = temp->next;
		}

		temp->next = new GenreNode(genre_);
	}

	void remove_genre(string genre_) {
		if (head == NULL) {
			cout << "There are no genres present !" << endl;
			return;
		}

		//Checking if the movie_to_delete is at Head
		if (genre_ == head->next->genre) {
			GenreNode* genre_to_delete = head;
			head = head->next;
			delete genre_to_delete;
			return;
		}

		GenreNode* temp = head;
		while (temp->next) {

			//Checking if there is a movie already in the List
			if (genre_ == temp->next->genre) {
				GenreNode* genre_to_delete = temp->next;
				temp->next = temp->next->next;

				delete genre_to_delete;
				cout << "Genre " << genre_ << " Deleted Succesfully !" << endl;
				return;
			}

			temp = temp->next;
		}

		cout << "Could not find the movie " << genre_ << " you were searching to delete" << endl;

	}

	void display_genres() {
		GenreNode* temp = head;

		if (head == NULL) {
			cout << "No movies to display" << endl;
		}

		while (temp) {
			temp->display_genre_node();
			temp = temp->next;
		}
	}

};

//	class MovieLinkNode
//	Purpose : A "Wrapper Node" used in Linked Lists that need to point to a MovieNode.
//
//	Why is this needed ? We cannot put MovieNode directly into a list because MovieNode is a heavy object used in the Tree. Instead, we create a lightweight node that points to the heavy MovieNode.
//	Attributes :
//		MovieNode * movieData : A pointer to the actual movie data.
//		MovieLinkNode* next : Pointer to the next link in the list.

class MovieLinkNode {
public:
	MovieNode* movieData; // Points to the Master Node (The Connection)
	MovieLinkNode* next;  // Points to the next link in the chain

	MovieLinkNode(MovieNode* m) {
		movieData = m;
		next = NULL;
	}
};

//	class MovieNodeList
//	Purpose : A Linked List of movies.This is used inside ActorNode(to list all movies an actor has done) and GenreVertex(to list all movies in a genre).
//
//	Attributes :
//		MovieLinkNode * head : Points to the first movie link.
//	Functions :
//		insert_movie(MovieNode*) : Adds a movie pointer to the list.
//		remove_movie(string) : Removes a movie from the list by title.
//		display_movies() : Prints the details of all movies in this list.

class MovieNodeList {
	int dotAnimationCount = 10;
public:
	MovieLinkNode* head;
	MovieNodeList() {
		head = NULL;
	}

	// JUST DECLARATIONS HERE
	void insert_movie(MovieNode* movie);
	void remove_movie(string title_);
	void display_movies();
};


//	class ActorNode
//	Purpose : Represents a single actor inside a specific movie's list of actors.
//
//	Attributes :
//		string actor_name : The actor's name.
//		MovieNodeList * movies : Crucial.This list stores pointers to all movies this actor has appeared in.
//		ActorNode * next : Pointer to the next actor in the list.
//	Functions :
//		display_co_actors() : It looks at the actor's movie list, goes into each movie, and prints the other actors in those movies.

class ActorNode {
public:
	string actor_name;
	MovieNodeList* movies;
	ActorNode* next;

	ActorNode(string actor_name_) {
		actor_name = actor_name_;
		movies = new MovieNodeList(); // Initialize this!
		next = NULL;
	}

	void display_actor_node() {
		cout << actor_name << " | ";
	}

	// JUST DECLARATION HERE
	void display_co_actors();
};


//	class ActorNodeList
//	Purpose : A Linked List that manages all the ActorNodes for a single movie.
//
//	Attributes :
//		ActorNode * head : Points to the first actor in the list.
//	Functions :
//		insert_actor(string) : Adds a new actor to the list(avoids duplicates).
//		remove_actor(string) : Deletes an actor from the list.
//		display_actors() : Prints all actors in the list.

class ActorNodeList {
public:
	ActorNode* head;
	ActorNodeList() {
		head = NULL;
	}

	void insert_actor(string actor) {
		//insertion at Head
		if (head == NULL) {
			head = new ActorNode(actor);
			return;
		}

		//Else insertion at Tail or the Last Node
		ActorNode* temp = head;
		while (temp->next) {

			//Checking if there is a movie already in the List
			if (actor == temp->actor_name) {
				cout << "Actor already exists !" << endl;
				return;
			}

			temp = temp->next;
		}

		temp->next = new ActorNode(actor);
	}

	void remove_actor(string actor) {
		if (head == NULL) {
			cout << "There are no actors present !" << endl;
			return;
		}

		//Checking if the actor_to_delete is at Head
		if (actor == head->next->actor_name) {
			ActorNode* actor_to_delete = head;
			head = head->next;
			delete actor_to_delete;
			return;
		}

		ActorNode* temp = head;
		while (temp->next) {

			//Checking if there is a movie already in the List
			if (actor == temp->next->actor_name) {
				ActorNode* actor_to_delete = temp->next;
				temp->next = temp->next->next;

				delete actor_to_delete;
				cout << "Actor " << actor << " Deleted Succesfully !" << endl;
				return;
			}

			temp = temp->next;
		}

		cout << "Could not find the Actor " << actor << " you were searching to delete" << endl;

	}

	void display_actors() {
		ActorNode* temp = head;

		if (head == NULL) {
			cout << "No movies to display" << endl;
		}

		ActorNode* temp2 = temp;
		while (temp) {
			temp->display_actor_node();
			temp = temp->next;
		}
		if (temp2) {
			cout << endl;
		}

	}
};

//	class MovieNode (The Core Class)
//	Purpose : The main object representing a Movie.This is the "Vertex" of graph and the "Data" of AVL Tree.
//
//	Attributes(Data) :
//		string title : Movie title.
//		string director : Director's name.
//		string rating : IMDb rating.
//		string release_year : Year of release.
//		GenreList * genre : A linked list of genres for this movie.
//		ActorNodeList* actors : A linked list of actors in this movie.
//	Attributes(Graph Traversal) :
//		bool visited : A flag used during BFS(Recommendations / Shortest Path) to ensure we don't process the same movie twice in an infinite loop.
//		MovieNode * parent : Used during Shortest Path to remember "Where did we come from?".If we go Movie A->Movie B, then B's parent is A.
//	Functions :
//		display_movie_node() : Prints all the details of the movie nicely.
//		update_movie_information() : Allows the user to interactively change the title, rating, etc., of the movie.

class MovieNode {
public:
	string title;
	GenreList* genre;
	ActorNodeList* actors;
	string director;
	string rating;
	string release_year;

	// for BFS
	bool visited;
	MovieNode* parent;


	//Single LinkedList
	//MovieNode* next;

	MovieNode() {
		genre = new GenreList();
		actors = new ActorNodeList();

		visited = false;
		parent = NULL;
	}

	void display_movie_node() {
		cout << "Title: " << title << " | Year: " << release_year << " | Rating: " << rating << endl;
		cout << "Director: " << director << endl;
		cout << "Genres: ";
		genre->display_genres(); // Call the function to print names
		cout << endl;
		cout << "Actors: ";
		actors->display_actors(); // Call the function to print names
		cout << "-----------------------------------" << endl;
	}

	void update_movie_information() {
		int choice;
		string input_string;
		int input_integer;
		float input_float;

		do {
			cout << "Enter the detail you want to update : " << endl;
			cout << "1. Title";
			cout << "2. genre";
			cout << "3. actors";
			cout << "4. director";
			cout << "5. rating";
			cout << "6. release_year";
			cin >> choice;

			if (choice > 6 || choice < 1) {
				cout << "You entered an Invalid choice !" << endl;
				continue;
			}


			if (choice == 1) {

				cout << "Enter the new Title" << endl;
				cin >> input_string;

				this->title = input_string;
			}
			else if (choice == 2) {
				genre->display_genres();
				int g_choice = 0;
				cout << "Choose if you want to add a genre or delete one " << endl;
				cout << "1. Delete (with name)" << endl;
				cout << "2. Insert a new Genre " << endl;
				cin >> g_choice;

				if (g_choice == 1) {
					cout << "Enter the genre you want to delete : " << endl;
					cin >> input_string;
					genre->remove_genre(input_string);
				}
				else if (g_choice == 2) {
					cout << "Enter the new genre you want to insert" << endl;
					cin >> input_string;
					genre->insert_genre(input_string);
				}
			}
			else if (choice == 3) {
				cout << "Enter the new Actor: ";
				cin >> input_string;

				//this->actors = input_string;
			}
			else if (choice == 4) {
				cout << "Enter the new Director: ";
				cin >> input_string;

				this->director = input_string;
			}
			else if (choice == 5) {
				cout << "Enter the new Rating (e.g., 8.5): ";
				cin >> input_float;

				this->rating = input_float;
			}
			else if (choice == 6) {
				cout << "Enter the new Release Year: ";
				cin >> input_integer;

				this->release_year = input_integer;
			}

		} while (choice > 6 || choice < 1);


	}
};


void MovieNodeList::insert_movie(MovieNode* movie) {
	if (head == NULL) {
		head = new MovieLinkNode(movie);
		return;
	}
	MovieLinkNode* temp = head;
	while (temp->next) {
		if (movie->title == temp->movieData->title) {

			// cout << "Movie already exists !" << endl;
			if (dotAnimationCount == 0) {
				cout << ".";
				dotAnimationCount = 10;
			}
			else {
				dotAnimationCount--;
			}
			return;
		}
		temp = temp->next;
	}
	temp->next = new MovieLinkNode(movie);
}

void MovieNodeList::remove_movie(string title_) {
	if (head == NULL) {
		cout << "There are no movies present !" << endl;
		return;
	}
	if (title_ == head->movieData->title) {
		MovieLinkNode* movie_to_delete = head;
		head = head->next;
		delete movie_to_delete;
		return;
	}
	MovieLinkNode* temp = head;
	while (temp->next) {
		if (title_ == temp->next->movieData->title) {
			MovieLinkNode* movie_to_delete = temp->next;
			temp->next = temp->next->next;
			delete movie_to_delete;
			cout << "Movie " << title_ << " Deleted Succesfully !" << endl;
			return;
		}
		temp = temp->next;
	}
	cout << "Could not find the movie " << title_ << " you were searching to delete" << endl;
}

void MovieNodeList::display_movies() {
	int count = 0;
	MovieLinkNode* temp = head;
	if (head == NULL) {
		cout << "No movies to display" << endl;
	}
	while (temp) {
		if (count < 15) {
		temp->movieData->display_movie_node();
		temp = temp->next;
		}
		else {
			break;
		}
		count++;
	}
	if (count >= 15) {
		cout << "Displayed first 15 movies only..." << endl;
	}
}

void ActorNode::display_co_actors() {
	MovieLinkNode* temp = movies->head;
	while (temp) {
		ActorNode* actors = temp->movieData->actors->head;
		while (actors) {
			if (actors->actor_name == actor_name) {
				actors = actors->next;
				continue;
			}
			cout << actors->actor_name << " | " << endl;
			actors = actors->next;
		}
		temp = temp->next;
	}
}