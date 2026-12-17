// Input: the length in input.txt. Output: one binary string per line in output.txt.
// --reverse selects the one-first strategy. --numbered decorates the output.
#include <array>
#include <cstddef>
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <string_view>
#include <utility>

using BranchOrder = std::array<char, 2>;
using Strategy = std::function<BranchOrder()>;
using Writer = std::function<void(std::ostream&, const std::string&)>;

Writer withLineNumbers(Writer write) {
    return [write = std::move(write), lineNumber = std::size_t{0}](
               std::ostream& output, const std::string& bits) mutable {
        output << ++lineNumber << ": ";
        write(output, bits);
    };
}

void generate(std::size_t length, const Strategy& strategy, const Writer& write,
              std::ostream& output) {
    const auto [first, second] = strategy();
    std::string bits(length, first);

    while (true) {
        write(output, bits);
        if (!output) {
            return;
        }

        // Advance the counter using the digit order chosen by the strategy.
        std::size_t position = bits.size();
        while (position > 0 && bits[position - 1] == second) {
            --position;
            bits[position] = first;
        }
        if (position == 0) {
            return;
        }
        bits[position - 1] = second;
    }
}

int main(int argc, char* argv[]) {
    Strategy strategy = [] { return BranchOrder{'0', '1'}; };
    bool numbered = false;

    for (int i = 1; i < argc; ++i) {
        const std::string_view option = argv[i];
        if (option == "--reverse") {
            strategy = [] { return BranchOrder{'1', '0'}; };
        } else if (option == "--numbered") {
            numbered = true;
        } else {
            std::cerr << "Usage: binary-patterns [--reverse] [--numbered]\n";
            return 1;
        }
    }

    std::ifstream input("input.txt");
    int length = 0;
    if (!(input >> length) || length < 0) {
        std::cerr << "Expected a non-negative length in input.txt\n";
        return 1;
    }

    std::ofstream output("output.txt");
    if (!output) {
        std::cerr << "Could not open output.txt\n";
        return 1;
    }

    Writer write = [](std::ostream& stream, const std::string& bits) {
        stream << bits << '\n';
    };
    if (numbered) {
        write = withLineNumbers(std::move(write));
    }

    generate(static_cast<std::size_t>(length), strategy, write, output);
    output.close();
    if (!output) {
        std::cerr << "Could not write output.txt\n";
        return 1;
    }
}
