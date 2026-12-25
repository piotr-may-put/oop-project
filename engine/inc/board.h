#pragma once;
 

namespace engine {
    class Board {
        private:
            int board[3][3];
            int capacity[3];
        public:
            Board();
            void makeMove(int track, int value);
            int getScore();
            bool isFull();
            void update(int track, int value);
    };
}
