package project;

public class Bridge {
    static {
        System.loadLibrary("bridge");
    }

    public native String sendCommand(String command);
}
