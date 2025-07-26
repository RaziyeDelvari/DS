void lazyInject(BJRTreeNode* parent, BJRTreeNode* newNode, int maxDepth, int currentDepth = 0) {
    if (currentDepth >= maxDepth) {
        parent->addChild(newNode);
        return;
    }

    bool dominated = false;

    for (auto child : parent->children) {
        if (child->ndCache.count(newNode->point->index)) continue;

        if (child->point->dominates(*newNode->point)) {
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
