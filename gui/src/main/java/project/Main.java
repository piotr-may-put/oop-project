package project;

public class Main {
    private static final int BOARD_SIZE = 3;
    private static final int BOARD_CELLS = BOARD_SIZE * BOARD_SIZE;

    private static final class GameState {
        final int status;
        final int score1;
        final int score2;
        final Integer winner; // null, gdy odpowiedź to pełny STATE w trakcie gry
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
        Bridge bridge = new Bridge();

        String startResp = bridge.sendCommand("START 0");
        System.out.println("START: " + startResp);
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

            if (lastState != null) {
                int[][] activeBoard = (currentPlayer == 1) ? lastState.board1 : lastState.board2;
                int candidate = findFreeColumn(activeBoard);
                if (candidate != -1) {
                    nextFreeCol = candidate;
                }
            }

            String placeResp = bridge.sendCommand("PLACE " + nextFreeCol);
            System.out.println("  -> " + placeResp);

            if (!placeResp.startsWith("STATE ")) {
                break;
            }

            GameState state = parseState(placeResp);
            lastState = state;
            printState(state);

            if (state.status == -1) {
                String winnerText = (state.winner != null) ? formatWinner(state.winner) : "brak (zwrócono pełny STATE)";
                System.out.println("Koniec gry! Wyniki: P1=" + state.score1 + ", P2=" + state.score2 + " | Zwycięzca: " + winnerText);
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
        int expectedRunning = 1 + 3 + 2 * BOARD_CELLS; // STATE + status + s1 + s2 + 18 komórek = 22
        int expectedFinished = expectedRunning + 1;    // + winner na końcu = 23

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


    private static String formatWinner(int winner) {
        return switch (winner) {
            case 1 -> "Gracz 1";
            case 2 -> "Gracz 2";
            case 0 -> "Remis";
            default -> "Nieznany (" + winner + ")";
        };
    }

    private static void printState(GameState state) {
        System.out.println("  Status: " + state.status + " | Wyniki: P1=" + state.score1 + " | P2=" + state.score2);
        if (state.board1 != null && state.board2 != null) {
            System.out.println("  Board 1: " + formatBoard(state.board1));
            System.out.println("  Board 2: " + formatBoard(state.board2));
        }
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
