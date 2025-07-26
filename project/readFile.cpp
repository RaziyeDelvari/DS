#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <memory>
#include <algorithm>
#include "DataPoint.hpp"
#include "BJRTreeNode.hpp"
#include "BJRTree.hpp"

int main() {
    std::ifstream infile("small.setup");
    if (!infile.is_open()) {
        std::cerr << "❌ Cannot open input file.\n";
        return 1;
    }

    std::ofstream out("small.out");
    if (!out.is_open()) {
        std::cerr << "❌ Cannot create output file.\n";
        return 1;
    }

    std::vector<std::unique_ptr<DataPoint>> allPoints;
    int maxStep = 0;
    int dimensions = -1;

    std::string line;
    while (std::getline(infile, line)) {
        std::istringstream iss(line);
        std::vector<int> tokens;
        int num;
        while (iss >> num) tokens.push_back(num);

        if (tokens.size() < 4) {
            std::cerr << "⚠️ Invalid line: " << line << "\n";
            continue;
        }

        if (dimensions == -1) {
            dimensions = tokens.size() - 3;
            std::cout << "📐 Dimensions detected: " << dimensions << "\n";
        }

        if ((int)tokens.size() != dimensions + 3) {
            std::cerr << "⚠️ Line dimension mismatch: " << line << "\n";
            continue;
        }

        int index = tokens[0];
        std::vector<int> values(tokens.begin() + 1, tokens.begin() + 1 + dimensions);
        int startTime = tokens[tokens.size() - 2];
        int endTime = tokens[tokens.size() - 1];

        allPoints.emplace_back(new DataPoint(values, index, startTime, endTime));
        maxStep = std::max(maxStep, endTime);
    }

    infile.close();

    BJRTree tree;
    int lazyDepth = 2;

    for (int step = 0; step <= maxStep; ++step) {
        for (const auto& point : allPoints) {
            if (point->isActive(step)) {
                auto* node = new BJRTreeNode(point.get());
                tree.lazyInject(tree.root, node, lazyDepth, 2);
            }
        }

        std::vector<int> skyline = tree.getSkylineIndices();
        std::sort(skyline.begin(), skyline.end());

        out << "Step " << step << ": ";
        for (int id : skyline)
            out << id << " ";
        out << "\n";
    }

    std::cout << "✅ Done. Output saved to my_output.txt\n";
    return 0;
}
