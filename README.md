# IMDb Movie Data Manager

## Overview
The **IMDb Movie Data Manager** is a high-performance C++ application designed to manage, search, and analyze movie datasets. Leveraging advanced data structures such as AVL Trees, Graphs, and Hash Tables, the system provides fast data retrieval, relationship analysis, and recommendation features based on shared actors and genres.

## Features

### 🔍 Search & Retrieval
- **Search by Title**: Efficient $O(\log n)$ lookup using an AVL Tree.
- **Search by Criteria**: Filter movies by **Genre**, **Actor**, **Year**, and **Rating Range**.

### 🎬 Analysis & Insights
- **Graph-Based Relationships**: Movies are connected via shared actors and genres, enabling deep network analysis.
- **Shortest Path**: Find the connection path between two movies (e.g., "Degrees of Separation").
- **Co-Actor Finder**: Identify actors who have worked together.
- **Smart Recommendations**: Suggest movies based on graph connectivity and similarity.

### 🛠 Data Management
- **Data Cleaning**: Parses raw CSV data, handles missing values, and formats it for processing.
- **CRUD Operations**: Update movie details or delete entries, with automatic changes reflected in all data structures.

## Data Structures Used

| Data Structure | Purpose | Complexity |
| :--- | :--- | :--- |
| **AVL Tree** | Stores primary movie records sorted by title. | $O(\log n)$ Search/Insert/Delete |
| **Hash Tables** | Indexes Actors and Genres for instant lookup. | $O(1)$ Average Case Lookup |
| **Graph** | Models relationships between movies. Nodes are movies; Edges represent shared metadata (Actors/Genres). | BFS/Shortest Path Algorithms |
| **Queue** | Used for traverse algorithms like Breadth-First Search (BFS). | $O(1)$ Enqueue/Dequeue |

## File Structure

- **`main.cpp`**: Entry point. Handles the menu loop and user interaction.
- **`MoviesTree.h`**: Implements the AVL Tree for storing and sorting movie objects.
- **`Graph.h`**: Manages the graph network of movies, including edge creation and traversal algorithms.
- **`HashTables.h`**: Contains hash map implementations for Actors and Genres.
- **`DataCleaningParsing.h`**: Utilities for reading the raw `movie_metadata.csv` and processing strings.
- **`DataStructures.h`**: Defines core data objects like `MovieNode`.
- **`Queue.h`**: Custom Queue implementation for graph traversals.

## Getting Started

### Prerequisites
- A C++ Compiler (GCC, Clang, or MSVC).
- `movie_metadata.csv` file in the project directory.

### Compilation
You can compile the project using `g++`:

```bash
g++ main.cpp -o MovieManager
```

*(Note: Ensure all `.h` files are in the same directory or properly included)*

### Running the Application
After compilation, run the executable:

```bash
./MovieManager
```

The system will first clean and load the dataset, build the internal graph structures, and then present the main menu.

## Usage Example

1. **Load Data**: The program automatically parses `movie_metadata.csv`.
2. **Main Menu**:
   ```text
   1. Search Movie by Title
   2. Search Movies by Genre
   3. Search Movies by Actor
   ...
   6. Get Movie Recommendations
   ...
   ```
3. **Select Option**: Enter the number corresponding to the desired action.

## Authors
- **Hamza Sardar Khan**
- **Hanzala Kareem**


## License
This project is open-source and available for educational purposes.
