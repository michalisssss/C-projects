#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// Function to create the maze
char** createMaze(int &rows, int &cols) {
    // Ensure minimum dimensions for the maze
    rows = max(rows, 5);
    cols = max(cols, 8);

    // Allocate memory for the maze
    char **maze = new char*[rows];
    for (int i = 0; i < rows; ++i) {
        maze[i] = new char[cols];
    }

    // Fill the maze with '*' on the borders and '.' inside
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (i == 0 || i == rows - 1 || j == 0 || j == cols - 1) {
                maze[i][j] = '*'; // Borders
            } else {
                maze[i][j] = '.'; // Inside
            }
        }
    }

    // Replace some '.' with '*' inside the maze
    int replacements = (rows * cols) / 10; // Replace 10% of the cells inside
    for (int k = 0; k < replacements; ++k) 
	{
        int i = rand() % (rows - 2) + 1; // Random row (not border)
        int j = rand() % (cols - 2) + 1; // Random column (not border)
        maze[i][j] = '*'; // Replace '.' with '*'
    }

    return maze; // Return the generated maze
}

// Function to print the maze
void printMaze(char **maze, int rows, int cols) {
    // Loop through the maze and print each cell
    for (int i = 0; i < rows; ++i) 
	{
        for (int j = 0; j < cols; ++j) 
		{
            cout << maze[i][j] << " ";
        }
        cout << endl;
    }
}

// Function to find the path from start to end in the maze
vector<pair<int, int>> findPath(char **maze, int rows, int cols, pair<int, int> start, pair<int, int> end) {
    vector<pair<int, int>> path;  // Vector to store the path

    // Check if start and end positions are valid (i.e., they should be on a path '.')
    if (maze[start.first][start.second] != '.' || maze[end.first][end.second] != '.') {
        throw "Invalid start or end position!";
    }

    int x = start.first;  // Current x position
    int y = start.second; // Current y position

    path.push_back(start); // Add the start position to the path

    // Try to find the path to the end position
    while (x != end.first || y != end.second) {
        if (x < end.first && maze[x + 1][y] == '.') {
            x++;  // Move down if possible
        } else if (x > end.first && maze[x - 1][y] == '.') {
            x--;  // Move up if possible
        } else if (y < end.second && maze[x][y + 1] == '.') {
            y++;  // Move right if possible
        } else if (y > end.second && maze[x][y - 1] == '.') {
            y--;  // Move left if possible
        } else {
            throw "No valid path found!";  // If no move is possible, throw an error
        }

        path.push_back({x, y});  // Add the current position to the path
    }

    return path;  // Return the path found
}

int main() {
    srand(time(0));  // Seed for random number generation

    int rows = 7, cols = 10;  // Maze dimensions

    // Generate the maze
    char **maze = createMaze(rows, cols);

    // Print the generated maze
    cout << "Generated Maze:" << endl;
    printMaze(maze, rows, cols);

    // Define valid start and end positions
    pair<int, int> start = {1, 2}; // Start position
    pair<int, int> end = {5, 8};   // End position

    try {
        // Find the path from start to end
        vector<pair<int, int>> path = findPath(maze, rows, cols, start, end);

        // Print the path
        cout << "\nPath from start to end:" << endl;
        for (auto step : path) {
            cout << "(" << step.first << ", " << step.second << ")" << endl;
        }
    } catch (const char* e) {
        // Print error message if pathfinding fails
        cout << "Error: " << e << endl;
    }

    // Free the allocated memory for the maze
    for (int i = 0; i < rows; ++i) {
        delete[] maze[i];
    }
    delete[] maze;

    return 0; // End of program
}

