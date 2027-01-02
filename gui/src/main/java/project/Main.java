package project;

public class Main {
    private static final int BOARD_SIZE = 3;
    private static final int BOARD_CELLS = BOARD_SIZE * BOARD_SIZE;

    private static final class GameState {
        final int status;
        final int score1;
        final int score2;
        final Integer winner;
        final int[][] board1;
        final int[][] board2;

        GameState(int status, int score1, int score2, Integer winner, int[][] board1, int[][] board2) {
            this.status = status;
            this.score1 = score1;
            this.score2 = score2;
            this.winner = winner;
            this.board1 = board1;
            this.board2 = board2;
        }
    }

    public static void main(String[] args) {
        int p1Type = 1; // AI
        int p2Type = 1; // AI
        int ai1Level = (args.length > 0) ? Integer.parseInt(args[0]) : 2; // EASY
        int ai2Level = (args.length > 1) ? Integer.parseInt(args[1]) : 0; // HARD

        Bridge bridge = new Bridge();

        String startCmd = String.format("START %d %d %d %d", p1Type, p2Type, ai1Level, ai2Level);
        String startResp = bridge.sendCommand(startCmd);
        System.out.println("START (" + startCmd + "): " + startResp);
        if (!"SUCCESS".equals(startResp)) {
            return;
        }

        int currentPlayer = 1;
        int nextFreeCol = 0;
        int maxTurns = 100;
        GameState lastState = null;

        for (int turn = 1; turn <= maxTurns; turn++) {
            String rollResp = bridge.sendCommand("ROLL");
            System.out.println("Tura " + turn + " | Gracz " + currentPlayer + " | " + rollResp);

            String moveCmd;
            if (currentPlayer == 1 && p1Type == 0) {
                if (lastState != null) {
                    int candidate = findFreeColumn(lastState.board1);
                    if (candidate != -1) {
                        nextFreeCol = candidate;
                    }
                }
                moveCmd = "PLACE " + nextFreeCol;
            } else {
                moveCmd = "PLACE_AI";
            }

            String moveResp = bridge.sendCommand(moveCmd);
            System.out.println("  -> " + moveResp);

            if (!moveResp.startsWith("STATE ")) {
                break;
            }

            GameState state = parseState(moveResp);
            lastState = state;
            System.out.println("  Wyniki: P1=" + state.score1 + " | P2=" + state.score2);
            System.out.println("  Board 1: " + formatBoard(state.board1));
            System.out.println("  Board 2: " + formatBoard(state.board2));

            if (state.status == -1) {
                System.out.println(
                        "Koniec gry! Wyniki: P1=" + state.score1 + ", P2=" + state.score2
                                + (state.winner != null ? " | Zwycięzca: " + state.winner : "")
                );
                break;
            }

            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
    }

    private static int findFreeColumn(int[][] board) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            for (int row = 0; row < BOARD_SIZE; row++) {
                if (board[col][row] == 0) {
                    return col;
                }
            }
        }
        return -1;
    }

    private static GameState parseState(String response) {
        String[] parts = response.trim().split("\\s+");
        int expectedRunning = 1 + 3 + 2 * BOARD_CELLS; // 22
        int expectedFinished = expectedRunning + 1;    // 23

        if (parts.length != expectedRunning && parts.length != expectedFinished) {
            throw new IllegalArgumentException(
                    "Niepoprawny format STATE (" + parts.length + " tokenów): " + response
            );
        }

        int status = Integer.parseInt(parts[1]);
        int score1 = Integer.parseInt(parts[2]);
        int score2 = Integer.parseInt(parts[3]);

        int[][] board1 = new int[BOARD_SIZE][BOARD_SIZE];
        int[][] board2 = new int[BOARD_SIZE][BOARD_SIZE];

        int idx = 4;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                board1[i][j] = Integer.parseInt(parts[idx++]);
            }
        }
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                board2[i][j] = Integer.parseInt(parts[idx++]);
            }
        }

        Integer winner = null;
        if (parts.length == expectedFinished) {
            winner = Integer.parseInt(parts[idx]);
        }

        return new GameState(status, score1, score2, winner, board1, board2);
    }

    private static String formatBoard(int[][] b) {
        StringBuilder sb = new StringBuilder("[");
        for (int i = 0; i < BOARD_SIZE; i++) {
            if (i > 0) sb.append(", ");
            sb.append("[");
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (j > 0) sb.append(" ");
                sb.append(b[i][j]);
            }
            sb.append("]");
        }
        sb.append("]");
        return sb.toString();
    }
}
