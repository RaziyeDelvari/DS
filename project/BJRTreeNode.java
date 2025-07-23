
import java.util.*;

public class BJRTreeNode {
    public DataPoint point;
    public BJRTreeNode parent;
    public List<BJRTreeNode> children = new ArrayList<>();
    public Set<Integer> ndCache = new HashSet<>();

    public BJRTreeNode(DataPoint point) {
        this.point = point;
    }

    public void addChild(BJRTreeNode child) {
        child.parent = this;
        children.add(child);
    }

    public void removeChild(BJRTreeNode child) {
        children.remove(child);
        child.parent = null;
    }
}
