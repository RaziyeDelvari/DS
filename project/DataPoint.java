public class DataPoint {
    public int[] values;
    public int index;
    public int startTime;
    public int endTime;

    public DataPoint(int[] values, int index, int startTime, int endTime) {
        this.values = values;
        this.index = index;
        this.startTime = startTime;
        this.endTime = endTime;
    }

    public boolean dominates(DataPoint other) {
        boolean betterInOne = false;
        for (int i = 0; i < values.length; i++) {
            if (this.values[i] > other.values[i]) return false;
            if (this.values[i] < other.values[i]) betterInOne = true;
        }
        return betterInOne;
    }

    public boolean isActive(int currentStep) {
        return currentStep >= startTime && currentStep <= endTime;
    }
}
