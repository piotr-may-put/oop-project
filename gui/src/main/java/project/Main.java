package project;

public class Main {
    public static void main(String[] args) {

        Bridge bridge = new Bridge();
        for (int i = 1; i <= 5; i++) {
            System.out.println("Adding: " + i + " and " + (i * i));
            String result = bridge.sendCommand("ADD " + i + " " + (i * i));
            System.out.println("Result: " + result);
        }

        for (int i = 1; i <= 5; i++) {
            System.out.println("Multiplying: " + i + " and " + (i * i));
            String result = bridge.sendCommand("MULTIPLY " + i + " " + (i * i));
            System.out.println("Result: " + result);
        }
    }
}
