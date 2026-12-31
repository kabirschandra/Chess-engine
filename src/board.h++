#pragma once
#include <tuple>
#include "bit_board.h++"
#include "piece_symbol.h++"
#include "board_setup.h++"

class Board {

    private:
    std::vector<BitBoard> boards;

    public:
    Board(bool setup = true) {
        uint8_t colCount = static_cast<uint8_t>(COLOURS_COUNT);
        this->boards.resize(PIECE_COUNT * colCount);

        
        for(uint8_t i = 0; i < PIECE_COUNT * colCount; i++) {
            this->boards[i] = BitBoard();
        }

        if(!setup) {
            return;
        }

        for(uint8_t i = 0; i < PIECE_COUNT * colCount; i++) {

            PIECE_TYPE type;
            PIECE_COLOUR colour;
            BitBoard &board = this->boards[i];

            if(i >= PIECE_COUNT) {
                colour = BLACK;
                type = static_cast<PIECE_TYPE>(i - PIECE_COUNT);

            } else {
                colour = WHITE;
                type = static_cast<PIECE_TYPE>(i);
            }

            BoardSetup::setup(board, type, colour);
        }

    }

    void place_piece(PIECE_TYPE type, PIECE_COLOUR colour, Position pos) {

        BitBoard &board = this->boards[type + colour];
        board.place_piece(pos);

        return;
    }

    void remove_piece(PIECE_TYPE type, PIECE_COLOUR colour, Position pos) {

        BitBoard &board = this->boards[type + colour];
        board.remove_piece(pos);

        return;
    }


    void move_piece(PIECE_TYPE type, PIECE_COLOUR colour, Position from, Position to) {

        BitBoard &board = this->boards[type + colour];
        board.move_piece(from, to);

        return;
    }


    std::tuple<PIECE_TYPE, PIECE_COLOUR> piece_at(Position pos) {

        for(uint8_t i = 0; i < this->boards.size(); i++) {

            if(this->boards[i].read_piece(pos)) {
                
                if(i >= PIECE_COUNT) { //Black
                    i -= PIECE_COUNT;
                    return {static_cast<PIECE_TYPE>(i), BLACK};

                } else { //White
                    return {static_cast<PIECE_TYPE>(i), WHITE};

                }
            }
        }

        return {PIECE_TYPE::P_NONE, PIECE_COLOUR::C_NONE};
    }


    void display(void) {

        std::cout << "\n";
        char rank = '8';
        for(uint8_t i = 0; i < BITBOARD_SIZE; i++) {

            std::cout << rank << "  ";
            rank--;
            for(uint8_t j = 0; j < BITBOARD_SIZE; j++) {

                auto [type, colour] = this->piece_at({i, j});

                std::string symbol = PieceSymbol::get_char(type, colour);

                std::cout << symbol << " ";
            }
            std::cout << "\n";
        }
        char file = 'a';
        std::cout << "\n   ";
        for(uint8_t i = 0; i < BITBOARD_SIZE; i++) {
            std::cout << file << "  ";
            file++;
        }
        std::cout << "\n\n";

        return;
    }

};
