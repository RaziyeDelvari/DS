#include <iostream>
#include <fstream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: ./compare_output your_output.txt expected_output.txt\n";
        return 1;
    }

    std::ifstream file1(argv[1]);
    std::ifstream file2(argv[2]);

    if (!file1.is_open() || !file2.is_open()) {
        std::cerr << "❌ Cannot open one or both files.\n";
        return 1;
    }

    std::string line1, line2;
    int lineNum = 1;
    bool match = true;

    while (true) {
        bool eof1 = !std::getline(file1, line1);
        bool eof2 = !std::getline(file2, line2);

        if (eof1 && eof2) break; // هر دو تمام شدن

        if (eof1 || eof2 || line1 != line2) {
            std::cout << "❌ Mismatch at line " << lineNum << ":\n";
            std::cout << "Your output    : " << line1 << "\n";
            std::cout << "Expected output: " << line2 << "\n\n";
            match = false;
        }

        ++lineNum;
    }

    if (match)
        std::cout << "✅ Output is correct! All lines match.\n";
    else
        std::cout << "⚠️ Output mismatch found.\n";

    return 0;
}
