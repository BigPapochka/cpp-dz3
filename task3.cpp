// Draft владеет динамическим массивом char. Ёмкость при расширении удваивается,
// если этого достаточно; для большого добавления сразу выделяется нужный объём.
// Copy-and-swap: копирующее присваивание создаёт временную копию и вызывает swap.
// Move-and-swap: перемещающее присваивание создаёт временный объект через move
// и обменивает с ним поля. Источник обычного move остаётся пустым.
// copy a a и move a a сохраняют содержимое a; после них append работает.

#include <cstddef>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Draft {
 public:
  Draft() : data(nullptr), size(0), capacity(0) {}

  ~Draft() {
    delete[] data;
  }

  Draft(const Draft& other) : Draft() {
    if (other.size != 0) {
      capacity = other.size + 1;
      data = new char[capacity];
      size = other.size;

      for (std::size_t i = 0; i < size; i++) {
        data[i] = other.data[i];
      }
      data[size] = '\0';
    }
  }

  Draft& operator=(const Draft& other) {
    Draft temp(other);
    swap(temp);
    return *this;
  }

  Draft(Draft&& other) noexcept
      : data(other.data), size(other.size), capacity(other.capacity) {
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
  }

  Draft& operator=(Draft&& other) noexcept {
    if (this != &other) {
      Draft temp(std::move(other));
      swap(temp);
    }
    return *this;
  }

  void swap(Draft& other) noexcept {
    std::swap(data, other.data);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
  }

  void append(const std::string& text) {
    if (text.empty()) {
      return;
    }

    const std::size_t maxSize = std::numeric_limits<std::size_t>::max();
    if (text.size() > maxSize - size - 1) {
      throw std::length_error("Text is too long");
    }
    std::size_t needed = size + text.size() + 1;

    if (needed > capacity) {
      std::size_t newCapacity = capacity;
      if (newCapacity <= maxSize / 2) {
        newCapacity *= 2;
      }
      if (newCapacity < needed) {
        newCapacity = needed;
      }

      char* newData = new char[newCapacity];
      for (std::size_t i = 0; i < size; i++) {
        newData[i] = data[i];
      }

      delete[] data;
      data = newData;
      capacity = newCapacity;
    }

    for (std::size_t i = 0; i < text.size(); i++) {
      data[size + i] = text[i];
    }
    size += text.size();
    data[size] = '\0';
  }

  void clear() noexcept {
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
  }

  friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
    if (draft.size == 0) {
      out << "(empty)";
    } else {
      for (std::size_t i = 0; i < draft.size; i++) {
        out << draft.data[i];
      }
    }
    return out;
  }

 private:
  char* data;
  std::size_t size;
  std::size_t capacity;
};

std::vector<std::string> split(const std::string& line) {
  std::vector<std::string> words(1);
  std::size_t it = 0;

  for (std::size_t index = 0; index < line.size(); index++) {
    char symbol = line[index];

    if (symbol == ' ' || symbol == '\t' || symbol == '\r') {
      if (index == 0 || line[index - 1] == ' ' ||
          line[index - 1] == '\t' || line[index - 1] == '\r') {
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

Draft& getDraft(std::map<std::string, Draft>& drafts,
                const std::string& name) {
  auto it = drafts.find(name);
  if (it == drafts.end()) {
    throw std::invalid_argument("Unknown draft");
  }
  return it->second;
}

int main() {
  std::map<std::string, Draft> drafts;
  std::string line;

  while (std::getline(std::cin, line)) {
    try {
      std::vector<std::string> words = split(line);
      if (words.empty()) {
        throw std::invalid_argument("Empty command");
      }

      const std::string& command = words[0];

      if (command == "new") {
        checkArguments(words, 2);
        drafts[words[1]].clear();
      } else if (command == "append") {
        checkArguments(words, 3);
        getDraft(drafts, words[1]).append(words[2]);
      } else if (command == "copy") {
        checkArguments(words, 3);
        Draft& destination = getDraft(drafts, words[1]);
        const Draft& source = getDraft(drafts, words[2]);
        destination = source;
      } else if (command == "move") {
        checkArguments(words, 3);
        Draft& destination = getDraft(drafts, words[1]);
        Draft& source = getDraft(drafts, words[2]);
        destination = std::move(source);
      } else if (command == "show") {
        checkArguments(words, 2);
        std::cout << getDraft(drafts, words[1]) << '\n';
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
