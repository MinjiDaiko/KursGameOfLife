#include <iostream>
#include <fstream>

const char Alive = '*';
const char Dead = '-';

char** CreateGameField(int rows, int cols) {
	char** field = new char* [rows];
	for (int i = 0; i < rows; ++i) {
		field[i] = new char[cols];
		for (int j = 0; j < cols; ++j) {
			field[i][j] = Dead;
		}
	}
	return field;
}

void deleteField(char** field, int rows) {
	for (int i = 0; i < rows; ++i) {
		delete[] field[i];
	}
	delete[] field;
}

bool readCells(std::ifstream& file, char** field, int rows, int cols) {
	int row, col;
	while (file >> std::ws && !file.eof()) {
		if (!(file >> row >> col)) {
			std::cerr << "Error reading cell coordinates." << std::endl;
			return false;
		}
		if (row < 0 || row >= rows || col < 0 || col >= cols) {
			std::cerr << "Error: Cell coordinates are out of bounds." << std::endl;
			return false;
		}
		field[row][col] = Alive;
	}
	return !file.bad();
}

int CountNeighbors(char** field, int rows, int cols, int row, int col) {
	int count = 0;
	for (int dd = -1; dd <= 1; ++dd) {
		for (int dc = -1; dc <= 1; ++dc) {
			int i = row + dd;
			int j = col + dc;

			if (i < 0 || i >= rows || j < 0 || j >= cols) {
				continue;
			}
			if (i == row && j == col) {
				continue;
			}
			if (field[i][j] == Alive) {
				count++;
			}
		}
	}
	return count;
}

bool calculateNEXT(char** current, char** next, int rows, int cols) {
	bool changed = false;

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			int neighbors = CountNeighbors(current, rows, cols, i, j);
			
			if (neighbors == 3) {
				next[i][j] = Alive;
			}
			else if (neighbors == 2) {
				next[i][j] = current[i][j];
			}
			else {
				next[i][j] = Dead;
			}

			if (next[i][j] != current[i][j]) {
				changed = true;
			}
		}
	}
	return changed;
}

long long printfield(char** field, int rows, int cols, int generation) {
	long long alive = 0;

	for (int i = 0; i < rows; ++i) {
		for (int j = 0; j < cols; ++j) {
			if (j > 0) {
				std::cout << ' ';
			}
			std::cout << field[i][j];
			if (field[i][j] == Alive) {
				alive++;
			}
		}
		std::cout << std::endl;
	}
	std::cout << "Generation:" << generation << ". Alive cells: " << alive << std::endl;
	return alive;
}

void play(char** current, char** next, int rows, int cols) {
	long long generation = 1;
	bool changed = true;

	while (true) {
		long long alive = printfield(current, rows, cols, generation);
		if (alive == 0) {
			std::cout << "All cells are dead. Game over." << std::endl;
			break;
		}
		if (!changed) {
			std::cout << "No changes in the field. Game over." << std::endl;
			break;
		}
		std::cout << std::endl;
		changed = calculateNEXT(current, next, rows, cols);

		char** temp = current;
		current = next;
		next = temp;
		generation++;
	}
}

int OpenFile() {
	std::ifstream file("input.txt");
	if (!file) {
		std::cerr << "Error opening file." << std::endl;
		return 1;
	}
	int rows, cols;
	if (!(file >> rows >> cols) || rows <= 0 || cols <= 0) {
		std::cerr << "Error reading rows and columns." << std::endl;
		return 1;
	}
	char** current = CreateGameField(rows, cols);

	if (!readCells(file, current, rows, cols)) {
		deleteField(current, rows);
		return 1;
	}
	file.close();

	char** next = CreateGameField(rows, cols);
	play(current, next, rows, cols);
	deleteField(current, rows);
	deleteField(next, rows);
	return 0;
}	

int main() {
	int result = OpenFile();
	std::cin.get();
	return result;
}
