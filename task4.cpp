// Своя команда filter_priority k оставляет заявки с priority >= k.
// IsCourse - именованный функтор для фильтрации по курсу
// filterRequests принимает правило через std::function.
// Лямбды используются при удалении неподходящих заявок, сортировке
// и фильтрации по приоритету. Последняя захватывает значение k.

#include <algorithm>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
 public:
  IsCourse(int course) : course_(course) {}

  bool operator()(const Request& request) const {
    return request.course == course_;
  }

 private:
  int course_;
};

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

void printRequests(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)\n";
    return;
  }

  bool first = true;
  for (const auto& request : requests) {
    if (!first) {
      std::cout << ' ';
    }
    std::cout << request.id << ':' << request.course << ':' << request.priority;
    first = false;
  }
  std::cout << '\n';
}

// predicate возвращает true для заявок, которые нужно оставить.
void filterRequests(std::vector<Request>& requests,
                    const std::function<bool(const Request&)>& predicate) {
  auto newEnd = std::remove_if(
      requests.begin(), requests.end(),
      [&predicate](const Request& request) { return !predicate(request); });
  requests.erase(newEnd, requests.end());
}

void sortPriority(std::vector<Request>& requests) {
  std::sort(requests.begin(), requests.end(),
            [](const Request& left, const Request& right) {
              return left.priority > right.priority;
            });
}

void filterPriority(std::vector<Request>& requests, int k) {
  std::function<bool(const Request&)> predicate = [k](const Request& request) {
    return request.priority >= k;
  };
  filterRequests(requests, predicate);
}

int main() {
  std::vector<Request> requests;
  std::string line;

  while (std::getline(std::cin, line)) {
    try {
      std::vector<std::string> words = split(line);
      if (words.empty()) {
        throw std::invalid_argument("Empty command");
      }

      const std::string& command = words[0];

      if (command == "add") {
        checkArguments(words, 4);
        int id = parseInt(words[1]);
        int course = parseInt(words[2]);
        int priority = parseInt(words[3]);
        requests.push_back(Request{id, course, priority});
      } else if (command == "print") {
        checkArguments(words, 1);
        printRequests(requests);
      } else if (command == "filter_course") {
        checkArguments(words, 2);
        int course = parseInt(words[1]);
        filterRequests(requests, IsCourse(course));
      } else if (command == "sort_priority") {
        checkArguments(words, 1);
        sortPriority(requests);
      } else if (command == "filter_priority") {
        checkArguments(words, 2);
        int k = parseInt(words[1]);
        filterPriority(requests, k);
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
