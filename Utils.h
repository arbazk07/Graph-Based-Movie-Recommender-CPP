#pragma once
#include <cctype>
#include <chrono>
#include <iostream>
#include <string>

using namespace std;

// ANSI COLORS
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

namespace Utils {
    // Clean string (keep alphanumeric + spaces, trimmed)
    inline string cleanString(const string& text) {
        string output;
        output.reserve(text.size());
        for (char c : text) {
            // Cast to unsigned char to prevent UB on negative char values
            if (std::isalnum(static_cast<unsigned char>(c)) || c == ' ' || c == ':' || c == '-') {
                output.push_back(c);
            }
        }
        size_t start = 0;
        while (start < output.size() && std::isspace(static_cast<unsigned char>(output[start]))) {
            ++start;
        }
        size_t end = output.size();
        while (end > start && std::isspace(static_cast<unsigned char>(output[end - 1]))) {
            --end;
        }
        return output.substr(start, end - start);
    }

    // Manual String to Int (supports optional leading sign)
    inline int stringToInt(const string& text) {
        size_t i = 0;
        while (i < text.size() && std::isspace(static_cast<unsigned char>(text[i]))) {
            ++i;
        }
        int sign = 1;
        if (i < text.size() && (text[i] == '-' || text[i] == '+')) {
            if (text[i] == '-') sign = -1;
            ++i;
        }
        int result = 0;
        for (; i < text.size(); ++i) {
            if (text[i] >= '0' && text[i] <= '9') {
                result = result * 10 + (text[i] - '0');
            }
        }
        return result * sign;
    }

    // Manual String to Double (supports optional leading sign)
    inline double stringToDouble(const string& text) {
        size_t i = 0;
        while (i < text.size() && std::isspace(static_cast<unsigned char>(text[i]))) {
            ++i;
        }
        double sign = 1.0;
        if (i < text.size() && (text[i] == '-' || text[i] == '+')) {
            if (text[i] == '-') sign = -1.0;
            ++i;
        }
        double result = 0.0;
        while (i < text.size() && text[i] != '.') {
            if (text[i] >= '0' && text[i] <= '9') {
                result = result * 10.0 + (text[i] - '0');
            }
            ++i;
        }
        if (i < text.size() && text[i] == '.') {
            ++i;
            double factor = 0.1;
            while (i < text.size()) {
                if (text[i] >= '0' && text[i] <= '9') {
                    result += (text[i] - '0') * factor;
                    factor *= 0.1;
                }
                ++i;
            }
        }
        return result * sign;
    }

    // Timer Class for Benchmarking
    class Timer {
        chrono::high_resolution_clock::time_point start;
    public:
        Timer() { start = chrono::high_resolution_clock::now(); }
        void printDuration() {
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            cout << CYAN << " [Time: " << duration.count() / 1000.0 << " ms]" << RESET << endl;
        }
    };
}
