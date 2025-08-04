#pragma once
#include "BJRTeeNode_test.cpp"
#include <vector>
#include <algorithm>
#include "DataPoint_test.hpp"

class BJRTree {
public:
    BJRTreeNode* root = new BJRTreeNode(nullptr);
    std::vector<bool> isMinimize;  // اضافه شده

    BJRTree(const std::vector<bool>& optimizationDirections)
        : isMinimize(optimizationDirections) {}

    void inject(BJRTreeNode* parent, BJRTreeNode* newNode) {
        bool dominated = false;

        for (auto child : parent->children) {
            if (child->ndCache.count(newNode->point->index)) continue;

            if (child->point->dominates(*newNode->point, isMinimize)) {
                inject(child, newNode);
                dominated = true;
                break;
            } else {
                child->ndCache.insert(newNode->point->index);
            }
        }

        if (!dominated) {
            parent->addChild(newNode);

            for (auto it = parent->children.begin(); it != parent->children.end(); ) {
                BJRTreeNode* child = *it;
                if (child == newNode) {
                    ++it;
                    continue;
                }

                if (newNode->point->dominates(*child->point, isMinimize)) {
                    it = parent->children.erase(it);
                    newNode->addChild(child);
                } else {
                    newNode->ndCache.insert(child->point->index);
                    ++it;
                }
            }
        }
    }

    void eject(BJRTreeNode* node) {
        if (!node || !node->parent) return;
        BJRTreeNode* parent = node->parent;
        parent->removeChild(node);

        for (auto child : node->children) {
            inject(parent, child);
        }

        node->children.clear();
    }

    void lazyInject(BJRTreeNode* parent, BJRTreeNode* newNode, int maxDepth, int currentDepth=0) {
        if (currentDepth >= maxDepth) {
            parent->addChild(newNode);
            return;
        }

        bool dominated = false;

        for (auto child : parent->children) {
            if (child->ndCache.count(newNode->point->index)) continue;

            if (child->point->dominates(*newNode->point, isMinimize)) {
                lazyInject(child, newNode, maxDepth, currentDepth + 1);
                dominated = true;
                break;
            } else {
                child->ndCache.insert(newNode->point->index);
            }
        }

        if (!dominated) {
            parent->addChild(newNode);

            for (auto it = parent->children.begin(); it != parent->children.end(); ) {
                BJRTreeNode* child = *it;
                if (child == newNode) {
                    ++it;
                    continue;
                }

                if (newNode->point->dominates(*child->point, isMinimize)) {
                    it = parent->children.erase(it);
                    newNode->addChild(child);
                } else {
                    newNode->ndCache.insert(child->point->index);
                    ++it;
                }
            }
        }
    }

    std::vector<int> getSkylineIndices() const {
        std::vector<int> result;
        for (auto child : root->children) {
            result.push_back(child->point->index);
        }
        std::sort(result.begin(), result.end());
        return result;
    }
};
