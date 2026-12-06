// Дополнительная команда avg выводит средний балл всех записей.
// Если журнал пуст, avg выбрасывает StateError.
// Пример ввода для своей команды:
// add 1 8
// add 2 9
// avg
// stop
// Вывод: 8.5

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

std::vector<std::string> split(const std::string& line) {
  std::vector<std::string> words(1);
  std::size_t it = 0;

  for (std::size_t index = 0; index < line.size(); index++) {
    char symbol = line[index];

    if (symbol == ' ' || symbol == '\t' || symbol == '\r') {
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

class LabError : public std::runtime_error {
 public:
  LabError(const std::string& message) : std::runtime_error(message) {}
};

class RangeError : public LabError {
 public:
  RangeError() : LabError("Score out of range") {}
};

class StateError : public LabError {
 public:
  StateError(const std::string& message = "Nothing to undo")
      : LabError(message) {}
};

class ParseError : public LabError {
 public:
  ParseError(const std::string& message) : LabError(message) {}
};

struct LabRecord {
  int id;
  int score;
};

void add(std::vector<LabRecord>& journal, int id, int score) {
  if (score > 10 || score < 0) {
    throw RangeError();
  }
  journal.push_back(LabRecord{id, score});
}

void undo(std::vector<LabRecord>& journal) {
  if (journal.empty()) {
    throw StateError();
  }
  journal.pop_back();
}

void list(const std::vector<LabRecord>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)\n";
    return;
  }

  bool first = true;
  for (const auto& record : journal) {
    if (!first) {
      std::cout << ' ';
    }
    std::cout << record.id << ':' << record.score;
    first = false;
  }
  std::cout << '\n';
}

float avg(const std::vector<LabRecord>& journal) {
  if (journal.empty()) {
    throw StateError("Journal is empty");
  }

  float sum = 0.0f;
  for (const auto& record : journal) {
    sum += record.score;
  }
  return sum / static_cast<float>(journal.size());
}

void checkArguments(const std::vector<std::string>& words,
                    std::size_t expected) {
  if (words.size() < expected) {
    throw ParseError("Missing arguments");
  }
  if (words.size() > expected) {
    throw ParseError("Unexpected arguments");
  }
}

int parseInt(const std::string& text) {
  std::size_t pos = 0;
  int value;

  try {
    value = std::stoi(text, &pos);
  } catch (const std::invalid_argument&) {
    throw ParseError("Invalid integer");
  } catch (const std::out_of_range&) {
    throw ParseError("Integer out of range");
  }

  if (pos != text.size()) {
    throw ParseError("Invalid integer");
  }
  return value;
}

int main() {
  std::vector<LabRecord> journal;
  std::string line;

  while (std::getline(std::cin, line)) {
    try {
      std::vector<std::string> words = split(line);
      if (words.empty()) {
        throw ParseError("Empty command");
      }

      const std::string& command = words[0];

      if (command == "add") {
        checkArguments(words, 3);
        int id = parseInt(words[1]);
        int score = parseInt(words[2]);
        add(journal, id, score);
      } else if (command == "undo") {
        checkArguments(words, 1);
        undo(journal);
      } else if (command == "list") {
        checkArguments(words, 1);
        list(journal);
      } else if (command == "avg") {
        checkArguments(words, 1);
        std::cout << avg(journal) << '\n';
      } else if (command == "stop") {
        checkArguments(words, 1);
        break;
      } else {
        throw ParseError("Unknown command");
      }
    } catch (const LabError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }
  return 0;
}
