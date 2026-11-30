#pragma once

#include <array>
#include <iostream>
#include <string>

using namespace std;

template <typename T>
class Grid {
public:
	Grid() { fill(T{}); }

	void fill(const T& value) {
		for (auto& row : data_) row.fill(value);
	}

	T get(int row, int col) const { return data_[row][col]; }
	void set(int row, int col, const T& value) { data_[row][col] = value; }

private:
	array<array<T, 9>, 9> data_{};
};

class SudokuBoard {
public:
	int get(int row, int col) const { return cells_.get(row, col); }
	void set(int row, int col, int value) { cells_.set(row, col, value); }
	bool isFixed(int row, int col) const { return fixed_.get(row, col); }

	void lockClues() {
		for (int row = 0; row < 9; ++row) {
			for (int col = 0; col < 9; ++col) {
				fixed_.set(row, col, cells_.get(row, col) != 0);
			}
		}
	}

	bool canPlace(int row, int col, int value) const {
		for (int i = 0; i < 9; ++i) {
			if (i != col && cells_.get(row, i) == value) return false;
			if (i != row && cells_.get(i, col) == value) return false;
		}
		const int box_row = row / 3 * 3;
		const int box_col = col / 3 * 3;
		for (int r = box_row; r < box_row + 3; ++r) {
			for (int c = box_col; c < box_col + 3; ++c) {
				if ((r != row || c != col) && cells_.get(r, c) == value) return false;
			}
		}
		return true;
	}

	bool findEmpty(int* row, int* col) const {
		for (int r = 0; r < 9; ++r) {
			for (int c = 0; c < 9; ++c) {
				if (cells_.get(r, c) == 0) {
					*row = r;
					*col = c;
					return true;
				}
			}
		}
		return false;
	}

	bool isFull() const {
		int row = 0;
		int col = 0;
		return !findEmpty(&row, &col);
	}

	bool isSolved() const {
		if (!isFull()) return false;
		for (int row = 0; row < 9; ++row) {
			array<bool, 10> seen{};
			for (int col = 0; col < 9; ++col) {
				const int value = get(row, col);
				if (value < 1 || value > 9 || seen[value]) return false;
				seen[value] = true;
			}
		}
		for (int col = 0; col < 9; ++col) {
			array<bool, 10> seen{};
			for (int row = 0; row < 9; ++row) {
				const int value = get(row, col);
				if (value < 1 || value > 9 || seen[value]) return false;
				seen[value] = true;
			}
		}
		for (int box_row = 0; box_row < 9; box_row += 3) {
			for (int box_col = 0; box_col < 9; box_col += 3) {
				array<bool, 10> seen{};
				for (int row = box_row; row < box_row + 3; ++row) {
					for (int col = box_col; col < box_col + 3; ++col) {
						const int value = get(row, col);
						if (value < 1 || value > 9 || seen[value]) return false;
						seen[value] = true;
					}
				}
			}
		}
		return true;
	}

	void print() const {
		cout << "\n    1 2 3   4 5 6   7 8 9\n";
		for (int row = 0; row < 9; ++row) {
			if (row % 3 == 0) cout << "  +-------+-------+-------+\n";
			cout << row + 1 << " |";
			for (int col = 0; col < 9; ++col) {
				const int value = get(row, col);
				cout << ' ' << (value == 0 ? '.' : static_cast<char>('0' + value));
				if (col % 3 == 2) cout << " |";
			}
			cout << '\n';
		}
		cout << "  +-------+-------+-------+\n";
	}

	string toString() const {
		string text(81, '0');
		for (int row = 0; row < 9; ++row) {
			for (int col = 0; col < 9; ++col) {
				text[row * 9 + col] = static_cast<char>('0' + get(row, col));
			}
		}
		return text;
	}

	string fixedString() const {
		string text(81, '0');
		for (int row = 0; row < 9; ++row) {
			for (int col = 0; col < 9; ++col) {
				text[row * 9 + col] = isFixed(row, col) ? '1' : '0';
			}
		}
		return text;
	}

	bool fromStrings(const string& board, const string& fixed) {
		if (board.size() != 81 || fixed.size() != 81) return false;
		for (size_t i = 0; i < 81; ++i) {
			if (board[i] < '0' || board[i] > '9') return false;
			if (fixed[i] != '0' && fixed[i] != '1') return false;
		}
		for (int row = 0; row < 9; ++row) {
			for (int col = 0; col < 9; ++col) {
				const size_t index = static_cast<size_t>(row * 9 + col);
				cells_.set(row, col, board[index] - '0');
				fixed_.set(row, col, fixed[index] == '1');
			}
		}
		return true;
	}

private:
	Grid<int> cells_;
	Grid<bool> fixed_;
};
