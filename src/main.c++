#include "board.h++"
#include "move.h++"

int main(void) {

    Board board;

    Move m(board, 'a', '9', 'a', '8');
    m.make();
    board.display();

    std::cout << "Captured: " << (int)m.get_captured() << "\n";

    return 0;
}

