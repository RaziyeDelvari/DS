import java.util.*;

public class BJRTree {
    public BJRTreeNode root = new BJRTreeNode(null);

    /**
     * Inject a new node into the BJR-tree according to dominance hierarchy.
     */
    public void inject(BJRTreeNode parent, BJRTreeNode newNode) {
        boolean dominated = false;

        // Try to find an existing child that dominates the new node
        for (BJRTreeNode child : new ArrayList<>(parent.children)) {
            // Skip if we've already seen this relation
            if (child.ndCache.contains(newNode.point.index)) continue;

            if (child.point.dominates(newNode.point)) {
                // This child dominates the new node → recurse into it
                inject(child, newNode);
                dominated = true;
                break;
            } else {
                // Cache that child does NOT dominate this node
                child.ndCache.add(newNode.point.index);
            }
        }

        if (!dominated) {
            // Insert as child since no one dominated it
            parent.addChild(newNode);

            // Reassign any existing children that are dominated by the new node
            for (BJRTreeNode child : new ArrayList<>(parent.children)) {
                if (child == newNode) continue; // skip self
                if (newNode.point.dominates(child.point)) {
                    parent.removeChild(child);
                    newNode.addChild(child);
                } else {
                    newNode.ndCache.add(child.point.index);
                }
            }
        }
    }

    /**
     * Eject a node from the tree and reinsert its children to preserve skyline.
     */
    public void eject(BJRTreeNode node) {
        if (node == null || node.parent == null) return;

        BJRTreeNode parent = node.parent;
        parent.removeChild(node);

        for (BJRTreeNode child : new ArrayList<>(node.children)) {
            inject(parent, child);
        }
        node.children.clear(); // Clean up links
    }

    /**
     * Get the indices of current skyline points (children of root).
     */
    public List<Integer> getSkylineIndices() {
        List<Integer> result = new ArrayList<>();
        for (BJRTreeNode node : root.children) {
            result.add(node.point.index);
        }
        Collections.sort(result); // Optional: for consistent comparison/output
        return result;
    }
}
