#pragma once
#include "DataPoint.hpp"
#include <vector>
#include <unordered_set>

class BJRTreeNode {
public:
    DataPoint* point;
    BJRTreeNode* parent = nullptr;
    std::vector<BJRTreeNode*> children;
    std::unordered_set<int> ndCache;

    BJRTreeNode(DataPoint* p) : point(p) {}

    void addChild(BJRTreeNode* child) {
        child->parent = this;
        children.push_back(child);
    }

    void removeChild(BJRTreeNode* child) {
        children.erase(std::remove(children.begin(), children.end(), child), children.end());
        child->parent = nullptr;
    }
};
