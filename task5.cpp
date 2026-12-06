// Моделируется один общий принтер. Статический флаг busy_ хранит состояние
// ресурса, acquired_ - владение конкретного стража. Копирование запрещено.
// Захват происходит в конструкторе, освобождение - только в деструкторе.
// При исключении released печатается до error, а затем проверка выводит free.
// Свой метод renew(minutes) увеличивает срок бронирования принтера.
// Первые два сценария демонстрируют обычный выход и исключение,
// третий — продление бронирования без повторного захвата ресурса.

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

class PrinterGuard {
 public:
  PrinterGuard(const std::string& name) : name_(name) {
    if (busy_) {
      throw std::runtime_error("Printer is busy");
    }
    busy_ = true;
    acquired_ = true;
    std::cout << "acquired " << name_ << '\n';
  }

  ~PrinterGuard() {
    if (acquired_) {
      acquired_ = false;
      busy_ = false;
      std::cout << "released " << name_ << '\n';
    }
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;

  void use() const {
    if (!acquired_) {
      throw std::runtime_error("Resource is not acquired");
    }
    std::cout << "using " << name_ << '\n';
  }

  void renew(int minutes) {
    if (!acquired_) {
      throw std::runtime_error("Resource is not acquired");
    }
    if (minutes <= 0 ||
        minutes > std::numeric_limits<int>::max() - leaseMinutes_) {
      throw std::invalid_argument("Invalid renewal time");
    }
    leaseMinutes_ += minutes;
    std::cout << "renewed " << name_ << ' ' << leaseMinutes_ << '\n';
  }

  int leaseMinutes() const { return leaseMinutes_; }

  static bool isBusy() { return busy_; }

 private:
  std::string name_;
  bool acquired_ = false;
  int leaseMinutes_ = 10;
  static inline bool busy_ = false;
};

void printState() {
  if (PrinterGuard::isBusy()) {
    std::cout << "busy\n";
  } else {
    std::cout << "free\n";
  }
}

int main() {
  // Если обычный выход из блока, то вызывается деструктор стража
  {
    PrinterGuard printer("lab-printer");
    printer.use();
  }
  printState();

  // Исключение покидает вложенный блок, уничтожая локального стража
  try {
    {
      PrinterGuard printer("lab-printer");
      throw std::runtime_error("Simulated failure");
    }
  } catch (const std::exception& error) {
    std::cout << "error: " << error.what() << '\n';
  }
  printState();

  // Продлеваем бронирование с 10 до 15 минут
  {
    PrinterGuard printer("lab-printer");
    printer.renew(5);
    printer.use();
  }
  printState();
  return 0;
}
