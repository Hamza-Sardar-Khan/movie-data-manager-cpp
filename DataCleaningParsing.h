#pragma once
#include <fstream>
#include "MoviesTree.h"
#include "HashTables.h"


// This file contains utility functions for CSV parsing and data cleaning


// ===========================================
// getField: Extracts a specific field from a CSV row
// ===========================================
// helper function to extract a specific field from a CSV row
// it handles quoted fields with commas correctly

string getField(string row, int desiredColumnIndex) {
	string field = "";
	int currentColumn = 0;
	bool inQuotes = false;

	for (int i = 0; i < row.length(); i++) {
		char c = row[i];

		if (c == '"') {
			inQuotes = !inQuotes; // Toggle quote state
		}
		else if (c == ',' && !inQuotes) {
			// If we hit a comma and are NOT in quotes, the previous field is finished
			if (currentColumn == desiredColumnIndex) {
				return field;
			}
			// Move to next column and reset buffer
			currentColumn++;
			field = "";
		}
		else {
			// Add character to current field
			field += c;
		}
	}
	// Handle the very last column (which doesn't have a trailing comma)
	if (currentColumn == desiredColumnIndex) {
		return field;
	}

	return ""; // Column not found
}


// ==========================================
// cleanString: Cleans a string by removing unwanted characters and trimming spaces
// ==========================================
// Clean a string by removing unwanted characters and trimming spaces
// Specifically removes Non-Breaking Space (0xC2 0xA0) byte sequences

string cleanString(string str) {
	string clean = "";
	for (int i = 0; i < str.length(); i++) {
		// Filter out the specific byte sequence for Non-Breaking Space (0xC2 0xA0)
		unsigned char c = str[i]; // using unsigned because we are dealing with byte values
		if (c == 0xC2 || c == 0xA0) {
			continue; // Skip these specific garbage bytes
		}
		clean += c;
	}

	// Trim (Remove spaces from start and end)
	if (clean.empty()) return "";

	// Trim Start
	int start = 0;
	while (start < clean.length() && clean[start] == ' ') start++;

	// Trim End
	int end = clean.length() - 1;
	while (end >= 0 && clean[end] == ' ') end--;

	if (end < start) return "";

	string trimmed = "";
	for (int i = start; i <= end; i++) {
		trimmed += clean[i];
	}

	return trimmed;
}

// isNull() : Checks if a string is considered null or missing

bool isNullEmpty(string str) {
	if (str == "" || str == "N/A" || str == "n/a" || str == "NA" || str == "null" || str == "NULL") {
		return true;
	}
	return false;
}

// ==========================================
//  cleanAndSaveDataset: Reads Raw, Writes Clean
// ==========================================
// Cleans the raw dataset and saves to a new file
// Drops rows with critical missing values
// Writes cleaned data in a new order with selected fields
// Parameters:
//   rawFilename : Input raw CSV file
//   cleanFilename : Output cleaned CSV file

void cleanAndSaveDataset(string rawFilename, string cleanFilename) {
	fstream rawFile;
	fstream cleanFile;
	rawFile.open(rawFilename, ios::in);
	cleanFile.open(cleanFilename, ios::out);

	if (!rawFile.is_open()) {
		cout << "Error: Could not open raw file " << rawFilename << endl;
		return;
	}

	string line;
	int rowCount = 0;
	int droppedCount = 0;

	// Write Header for the new file
	cleanFile << "Title,Director,Year,Rating,Genres,Actor1,Actor2,Actor3" << endl;

	while (getline(rawFile, line)) {
		if (rowCount == 0) { 
			rowCount++;
			continue; // Skip raw header
		} 

		// Extract using ORIGINAL indices
		string title = cleanString(getField(line, 11));
		string director = cleanString(getField(line, 1));
		string year = cleanString(getField(line, 23));
		string rating = cleanString(getField(line, 25));
		string genreStr = cleanString(getField(line, 9));
		string actor1 = cleanString(getField(line, 10));
		string actor2 = cleanString(getField(line, 6));
		string actor3 = cleanString(getField(line, 14));

		string actors = actor1 + actor2 + actor3;

		// HANDLING MISSING VALUES
		// If critical info is missing, DROP the row.
		if (isNullEmpty(title) || isNullEmpty(director) || isNullEmpty(year) || isNullEmpty(rating) || isNullEmpty(genreStr) || isNullEmpty(actors)) {
			droppedCount++;
			continue; // Skip this row
		}

		// Since we are writing a CSV, we must ensure our data doesn't contain commas.
		// If a title has a comma, it breaks the CSV format.
		// We will replace commas in the content with spaces etc.

		for (int i = 0; i < title.length(); i++) {
			if (title[i] == ',') {
				title[i] = ' ';
			}
		}
		for (int i = 0; i < director.length(); i++) {
			if (director[i] == ',') {
				director[i] = ' ';
			}
		}
		for (int i = 0; i < genreStr.length(); i++) {
			if (genreStr[i] == ',') {
				genreStr[i] = '|';
			}
		}

		// Write to new file in an order: 0,1,2,3,4,5,6,7
		cleanFile << title << ","
			<< director << ","
			<< year << ","
			<< rating << ","
			<< genreStr << ","
			<< actor1 << ","
			<< actor2 << ","
			<< actor3 << endl;
	}

	rawFile.close();
	cleanFile.close();

	cout << "Data Cleaning Complete!" << endl;
	cout << "Rows Dropped (Missing Values): " << droppedCount << endl;
	cout << "Cleaned data saved to: " << cleanFilename << endl;
}


// ==========================================
//  MAIN PARSER: Reads file and prints data
// ==========================================
// Parses the cleaned CSV file and populates the Movies AVL Tree, Actor Hash Table, and Genre Hash Table

void parseCSV(string filename, Movies& moviesTree, ActorHashTable& actorTable, GenreHashTable& genreTable) {
	fstream myFile;
	myFile.open(filename, ios::in);

	if (!myFile.is_open()) {
		cout << "Error: Could not open file " << filename << endl;
		return;
	}

	string line;
	int rowCount = 0;

	// Read the file line by line
	while (getline(myFile, line)) {
		// Skip empty lines
		if (line.empty()) {
			continue;
		}

		// Skip the Header row (first row)
		if (rowCount == 0) {
			rowCount++;
			continue;
		}

		// EXTRACTING DATA
		// Indices calculated from CSV header:
		// 1: director_name
		// 6: actor_2_name
		// 9: genres
		// 10: actor_1_name
		// 11: movie_title
		// 14: actor_3_name
		// 23: title_year
		// 25: imdb_score

		// Extract Raw Strings
		string title = getField(line, 0);
		string director = getField(line, 1);
		string year = getField(line, 2);
		string rating = getField(line, 3);
		string genreStr = getField(line, 4);
		string actor1 = getField(line, 5);
		string actor2 = getField(line, 6);
		string actor3 = getField(line, 7);

		// Create the Movie Node
		MovieNode* newMovie = new MovieNode();
		newMovie->title = title;
		newMovie->director = director;
		newMovie->release_year = year;
		newMovie->rating = rating;

		// Handle Genres & Populate Genre Hash Table
		string tempGenre = "";
		
		for (int i = 0; i < genreStr.length(); i++) {
			// Split by '|'
			if (genreStr[i] == '|') {

				if (tempGenre != "") {
					newMovie->genre->insert_genre(tempGenre); // add to movie's genre list
					genreTable.insert_genre_mapping(tempGenre, newMovie); // add to genre hash table
				}

				tempGenre = "";
			}
			else {
				tempGenre += genreStr[i]; // add char to temp genre
			}
		}
		// Insert the last genre after loop
		if (tempGenre != "") {
			newMovie->genre->insert_genre(tempGenre); // add to movie's genre list
			genreTable.insert_genre_mapping(tempGenre, newMovie); // add to genre hash table
		}

		// Handle Actors & Populate Actor Hash Table
		if (actor1 != "") {
			newMovie->actors->insert_actor(actor1); // add to movie's actor list
			actorTable.insert_actor_mapping(actor1, newMovie); // add to actor hash table
		}
		if (actor2 != "") {
			newMovie->actors->insert_actor(actor2);
			actorTable.insert_actor_mapping(actor2, newMovie);
		}
		if (actor3 != "") { 
			newMovie->actors->insert_actor(actor3);
			actorTable.insert_actor_mapping(actor3, newMovie);
		}

		// Insert into AVL Tree
		moviesTree.insert(newMovie);

		rowCount++;
	}

	myFile.close();
	cout << "\nData Loaded Successfully! Total Movies: " << rowCount - 1 << endl; // excluding header
}