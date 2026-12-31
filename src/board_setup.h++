#pragma once
#include "bit_board.h++"

namespace BoardSetup {

    Position invert_position(Position pos) {
        return {static_cast<uint8_t>(BITBOARD_SIZE - pos.row), pos.column};
    }


    void setup(BitBoard &board, PIECE_TYPE type, PIECE_COLOUR colour) {

        std::vector<Position> positions = {};

        switch(type) {
            case PAWN: {

                positions = {
                    {1,0}, {1,1}, {1,2}, {1,3}, {1,4}, {1,5}, {1,6}, {1,7},
                };

                break;
            } case BISHOP: {

                positions = {
                    {0, 2}, {0, 5},
                };
                break;
            } case KNIGHT: {

                positions = {
                    {0, 1}, {0, 6},
                };
                break;
            } case ROOK: {

                positions = {
                    {0, 0}, {0, 7},
                };
                break;
            } case QUEEN: {

                positions = {
                    {0, 3},
                };
                break;
            } case KING: {

                positions = {
                    {0, 4},
                };
                break;

            } case P_NONE: {

                break;
            } default: {

            }
        }

        if(colour == WHITE) { //Invert
            for(Position &pos : positions) {
                pos.row = BITBOARD_SIZE - pos.row - 1;
            }
        }

        for(Position pos : positions) {
            board.place_piece(pos);
        }

        return;
    }


};


