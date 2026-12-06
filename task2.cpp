// PairValue требует вывод значения в ostream и сравнение с результатом
// преобразуемым в bool. Концепт применяется к обоим типам Pair.
// Например, для struct Lenuk { long long vodka_amount; }; Pair<Lenuk, int> не
// компилируется: у Lenuk не определены операторы << и ==. Своё дополнение:
// reversed() возвращает новую пару с обратным порядком полей. Например,
// Pair<string, int>("Ivanov", 239) превращается в пару (239, Ivanov).

#include <concepts>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

template <typename H>
concept PairValue = requires(std::ostream& out, const H& a, const H& b) {
  out << a;
  { a == b } -> std::convertible_to<bool>;
};

template <typename T, typename U>
  requires PairValue<T> && PairValue<U>
class Pair {
 public:
  T first;
  U second;

  Pair(T first_value, U second_value)
      : first{first_value}, second{second_value} {}

  bool operator==(const Pair& other) const {
    if (first == other.first) {
      if (second == other.second) {
        return true;
      }
    }
    return false;
  }

  friend std::ostream& operator<<(std::ostream& out, const Pair& value) {
    out << '(' << value.first << ", " << value.second << ')';
    return out;
  }

  Pair<U, T> reversed() const { return Pair<U, T>(second, first); }
};

std::vector<std::string> split(const std::string& line) {
  std::vector<std::string> words(1);
  std::size_t it = 0;

  for (std::size_t index = 0; index < line.size(); index++) {
    char symbol = line[index];

    if (symbol == ' ' || symbol == '\r') {
      if (index == 0 || line[index - 1] == ' ' || line[index - 1] == '\t' ||
          line[index - 1] == '\r') {
        continue;
      }
      words.push_back("");
      it++;
    } else {
      words[it].push_back(symbol);
    }
  }

  if (words[it].empty()) {
    words.pop_back();
  }
  return words;
}

void checkArguments(const std::vector<std::string>& words,
                    std::size_t expected) {
  if (words.size() != expected) {
    throw std::invalid_argument("Invalid arguments");
  }
}

int parseInt(const std::string& text) {
  std::size_t pos = 0;
  int value = std::stoi(text, &pos);

  if (pos != text.size()) {
    throw std::invalid_argument("Invalid integer");
  }
  return value;
}

template <typename P>
void printJournal(const std::vector<P>& journal) {
  bool first = true;
  for (const auto& value : journal) {
    if (!first) {
      std::cout << ' ';
    }
    std::cout << value;
    first = false;
  }
  std::cout << '\n';
}

void findRoom(const std::vector<Pair<std::string, int>>& room,
              const std::string& name) {
  for (const auto& value : room) {
    if (value.first == name) {
      std::cout << value << '\n';
      return;
    }
  }
  throw std::runtime_error("Record not found");
}

template <typename P>
void compareRecords(const std::vector<P>& journal, int i, int j) {
  if (i < 0 || j < 0 || static_cast<std::size_t>(i) >= journal.size() ||
      static_cast<std::size_t>(j) >= journal.size()) {
    throw std::out_of_range("Invalid index");
  }

  // Сравнение обязательно выполняется через operator== класса Pair.
  if (journal[i] == journal[j]) {
    std::cout << "equal\n";
  } else {
    std::cout << "not equal\n";
  }
}

int main() {
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;
  std::string line;

  while (std::getline(std::cin, line)) {
    try {
      std::vector<std::string> words = split(line);
      if (words.empty()) {
        throw std::invalid_argument("Empty command");
      }

      const std::string& command = words[0];

      if (command == "put") {
        checkArguments(words, 4);
        if (words[1] == "room") {
          int aud = parseInt(words[3]);
          room.push_back(Pair<std::string, int>(words[2], aud));
        } else if (words[1] == "course") {
          int slot = parseInt(words[2]);
          course.push_back(Pair<int, std::string>(slot, words[3]));
        } else {
          throw std::invalid_argument("Unknown journal");
        }
      } else if (command == "print") {
        checkArguments(words, 2);
        if (words[1] == "room") {
          printJournal(room);
        } else if (words[1] == "course") {
          printJournal(course);
        } else {
          throw std::invalid_argument("Unknown journal");
        }
      } else if (command == "find") {
        checkArguments(words, 3);
        if (words[1] != "room") {
          throw std::invalid_argument("Unknown journal");
        }
        findRoom(room, words[2]);
      } else if (command == "eq") {
        checkArguments(words, 4);
        int i = parseInt(words[2]);
        int j = parseInt(words[3]);

        if (words[1] == "room") {
          compareRecords(room, i, j);
        } else if (words[1] == "course") {
          compareRecords(course, i, j);
        } else {
          throw std::invalid_argument("Unknown journal");
        }
      } else if (command == "quit") {
        checkArguments(words, 1);
        break;
      } else {
        throw std::invalid_argument("Unknown command");
      }
    } catch (const std::exception&) {
      std::cout << "error\n";
    }
  }
  return 0;
}
