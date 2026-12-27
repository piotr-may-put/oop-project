package project;

public class Main {
    public static void main(String[] args) {

        Bridge bridge = new Bridge();
        String result = bridge.sendCommand("START 0");
        System.out.println("Result: " + result);
        for (int i = 1; i <= 5; i++) {

            System.out.println("Getting dice: ");
            result = bridge.sendCommand("ROLL");
            System.out.println("Result: " + result);
        }
    }
}
