#pragma once
#include "DataPoint_test.hpp"
#include <vector>
#include <unordered_set>
#include <algorithm>

class BJRTreeNode {
public:
    DataPoint* point;
    BJRTreeNode* parent = nullptr;
    std::vector<BJRTreeNode*> children;
    std::unordered_set<int> ndCache;

    BJRTreeNode(DataPoint* p) : point(p) {}

    // جلوگیری از کپی ناخواسته
    BJRTreeNode(const BJRTreeNode&) = delete;
    BJRTreeNode& operator=(const BJRTreeNode&) = delete;

    void addChild(BJRTreeNode* child) {
        child->parent = this;
        children.push_back(child);
    }

    void removeChild(BJRTreeNode* child) {
        children.erase(std::remove(children.begin(), children.end(), child), children.end());
        child->parent = nullptr;
    }

    void removeChildAndDelete(BJRTreeNode* child) {
        removeChild(child);
        delete child;
    }

    ~BJRTreeNode() {
        for (auto child : children) {
            delete child;
        }
        delete point; // اگر مالک point هست
    }
};
