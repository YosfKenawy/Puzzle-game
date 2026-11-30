#pragma once

#include <array>
#include <iostream>
#include <string>

template <typename T>
class Grid {
 public:
  Grid() { Fill(T{}); }

  void Fill(const T& value) {
    for (auto& row : data_) row.fill(value);
  }

  T Get(int row, int col) const { return data_[row][col]; }
  void Set(int row, int col, const T& value) { data_[row][col] = value; }

 private:
  std::array<std::array<T, 9>, 9> data_{};
};

class SudokuBoard {
 public:
  int Get(int row, int col) const { return cells_.Get(row, col); }
  void Set(int row, int col, int value) { cells_.Set(row, col, value); }
  bool IsFixed(int row, int col) const { return fixed_.Get(row, col); }

  void LockClues() {
    for (int row = 0; row < 9; ++row) {
      for (int col = 0; col < 9; ++col) {
        fixed_.Set(row, col, cells_.Get(row, col) != 0);
      }
    }
  }

  bool CanPlace(int row, int col, int value) const {
    for (int i = 0; i < 9; ++i) {
      if (i != col && cells_.Get(row, i) == value) return false;
      if (i != row && cells_.Get(i, col) == value) return false;
    }
    const int box_row = row / 3 * 3;
    const int box_col = col / 3 * 3;
    for (int r = box_row; r < box_row + 3; ++r) {
      for (int c = box_col; c < box_col + 3; ++c) {
        if ((r != row || c != col) && cells_.Get(r, c) == value) return false;
      }
    }
    return true;
  }

  bool FindEmpty(int* row, int* col) const {
    for (int r = 0; r < 9; ++r) {
      for (int c = 0; c < 9; ++c) {
        if (cells_.Get(r, c) == 0) {
          *row = r;
          *col = c;
          return true;
        }
      }
    }
    return false;
  }

  bool IsFull() const {
    int row = 0;
    int col = 0;
    return !FindEmpty(&row, &col);
  }

  bool IsSolved() const {
    if (!IsFull()) return false;
    for (int row = 0; row < 9; ++row) {
      std::array<bool, 10> seen{};
      for (int col = 0; col < 9; ++col) {
        const int value = Get(row, col);
        if (value < 1 || value > 9 || seen[value]) return false;
        seen[value] = true;
      }
    }
    for (int col = 0; col < 9; ++col) {
      std::array<bool, 10> seen{};
      for (int row = 0; row < 9; ++row) {
        const int value = Get(row, col);
        if (value < 1 || value > 9 || seen[value]) return false;
        seen[value] = true;
      }
    }
    for (int box_row = 0; box_row < 9; box_row += 3) {
      for (int box_col = 0; box_col < 9; box_col += 3) {
        std::array<bool, 10> seen{};
        for (int row = box_row; row < box_row + 3; ++row) {
          for (int col = box_col; col < box_col + 3; ++col) {
            const int value = Get(row, col);
            if (value < 1 || value > 9 || seen[value]) return false;
            seen[value] = true;
          }
        }
      }
    }
    return true;
  }

  void Print() const {
    std::cout << "\n    1 2 3   4 5 6   7 8 9\n";
    for (int row = 0; row < 9; ++row) {
      if (row % 3 == 0) std::cout << "  +-------+-------+-------+\n";
      std::cout << row + 1 << " |";
      for (int col = 0; col < 9; ++col) {
        const int value = Get(row, col);
        std::cout << ' ' << (value == 0 ? '.' : static_cast<char>('0' + value));
        if (col % 3 == 2) std::cout << " |";
      }
      std::cout << '\n';
    }
    std::cout << "  +-------+-------+-------+\n";
  }

  std::string ToString() const {
    std::string text(81, '0');
    for (int row = 0; row < 9; ++row) {
      for (int col = 0; col < 9; ++col) {
        text[row * 9 + col] = static_cast<char>('0' + Get(row, col));
      }
    }
    return text;
  }

  std::string FixedString() const {
    std::string text(81, '0');
    for (int row = 0; row < 9; ++row) {
      for (int col = 0; col < 9; ++col) {
        text[row * 9 + col] = IsFixed(row, col) ? '1' : '0';
      }
    }
    return text;
  }

  bool FromStrings(const std::string& board, const std::string& fixed) {
    if (board.size() != 81 || fixed.size() != 81) return false;
    for (std::size_t i = 0; i < 81; ++i) {
      if (board[i] < '0' || board[i] > '9') return false;
      if (fixed[i] != '0' && fixed[i] != '1') return false;
    }
    for (int row = 0; row < 9; ++row) {
      for (int col = 0; col < 9; ++col) {
        const std::size_t index = static_cast<std::size_t>(row * 9 + col);
        cells_.Set(row, col, board[index] - '0');
        fixed_.Set(row, col, fixed[index] == '1');
      }
    }
    return true;
  }

 private:
  Grid<int> cells_;
  Grid<bool> fixed_;
};
