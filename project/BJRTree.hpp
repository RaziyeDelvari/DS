#pragma once
#include "BJRTreeNode.hpp"

class BJRTree {
public:
    BJRTreeNode* root = new BJRTreeNode(nullptr);

    void inject(BJRTreeNode* parent, BJRTreeNode* newNode) {
        bool dominated = false;

        for (auto child : parent->children) {
            if (child->ndCache.count(newNode->point->index)) continue;
            if (child->point->dominates(*newNode->point)) {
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

                if (newNode->point->dominates(*child->point)) {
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

    std::vector<int> getSkylineIndices() const {
        std::vector<int> result;
        for (auto child : root->children) {
            result.push_back(child->point->index);
        }
        std::sort(result.begin(), result.end());
        return result;
    }
};
