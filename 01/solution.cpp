#include <fstream>
#include <charconv>
#include <string>
#include <cstdint>
#include <iostream>
#include <stdexcept>

int zeros_in_rotation(int_fast16_t pos, int_fast16_t clicks);
int_fast16_t process_line(const std::string &line);
int_fast16_t rotate_dial(const int_fast16_t &pos, const int_fast16_t &clicks);

constexpr int NUMS_ON_DIAL = 100;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Missing file path for input data";
        return 1;
    }

    char *filename = argv[1];
    std::ifstream input_data(filename);
    if (!input_data) {
        std::cerr << "Error opening file: " << filename << "\n";
        return 1;
    }

    int_fast16_t dial_position = 50;
    int count_ended_on_zero = 0;
    int count_intermediary_zeros = 0;
    int line_number = 0;
    std::string line;
    while (getline(input_data, line)) {
        ++line_number;
        if (line.empty()) {
            continue;
        }

        if (line.size() < 2) {
            std::cerr << "Bad line " << line_number << ": " << line << '\n';
            continue;
        }

        try {
            int_fast16_t clicks = process_line(line);
            if (clicks == 0) continue; // A rotation of 0/nothing

            count_intermediary_zeros += zeros_in_rotation(dial_position, clicks);
            dial_position = rotate_dial(dial_position, clicks);
            if (dial_position == 0) {
                ++count_ended_on_zero;
                --count_intermediary_zeros;
            }
        } catch (const std::exception& e) {
            std::cerr << "Error on line " << line_number << ": " << e.what()
                      << " (line content: " << line << ")\n";
            return 1;
        }
    }

    if (input_data.bad() || !input_data.eof()) {
        std::cerr << "Error reading file" << std::endl;
    }

    std::cout << "Part 1 - Number of Zeros: " << count_ended_on_zero << std::endl;
    std::cout << "Part 2 - Number of Zeros: " << count_ended_on_zero + count_intermediary_zeros << std::endl;

    return 0;
}

int zeros_in_rotation(int_fast16_t pos, int_fast16_t clicks) {
    const int p = static_cast<int>(pos);
    const int distance = std::abs(static_cast<int>(clicks));

    int steps_to_zero;
    if (clicks > 0) {
        steps_to_zero = (p == 0) ? NUMS_ON_DIAL : (NUMS_ON_DIAL - p);
    } else {
        steps_to_zero = (p == 0) ? NUMS_ON_DIAL : p;
    }

    if (distance < steps_to_zero) {
        return 0;
    }

    int remaining = distance - steps_to_zero;
    return 1 + remaining / NUMS_ON_DIAL;
}


int_fast16_t process_line(const std::string &line) {
    int_fast16_t value;
    const char* first = line.data() + 1;
    const char* last  = line.data() + line.size();

    auto res = std::from_chars(first, last, value);
    if (res.ec != std::errc{} || res.ptr != last || value <= 0) {
        throw std::runtime_error("Parse error, invalid entry");
    }

    char direction = line[0];
    if (direction == 'L') {
        return -value;
    }

    return value;
}

int_fast16_t rotate_dial(const int_fast16_t &pos, const int_fast16_t &clicks) {
    int raw = static_cast<int>(pos) + static_cast<int>(clicks);

    int wrapped = ((raw % NUMS_ON_DIAL) + NUMS_ON_DIAL) % NUMS_ON_DIAL;

    return static_cast<int_fast16_t>(wrapped);
}

