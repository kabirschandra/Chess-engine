#pragma once
#include <string>
#include <iostream>
#include <cctype>
#include <limits>
#include <cmath>
#include "board.h++"


class Move {

    private:
    Board &board;
    Position from;
    Position to;
    PIECE_TYPE promotion;

    PIECE_TYPE type;
    PIECE_COLOUR colour;

    PIECE_TYPE captured;
    bool firstMove = false;

    bool initialised = false;

    public:
    Move(Board &board, Position from, Position to, PIECE_TYPE promotion = P_NONE, bool firstMove = false) : board(board) {
        init(from, to, promotion, firstMove);
    }

    Move(Board &board, char fileFrom, char rankFrom, char fileTo, char rankTo, char promotion = '\0', bool firstMove = false) : board(board) {

        Position from({static_cast<uint8_t>('8' - rankFrom), static_cast<uint8_t>(fileFrom - 'a')});
        Position to({static_cast<uint8_t>('8' - rankTo), static_cast<uint8_t>(fileTo - 'a')});

        if(fileFrom < 'a' || fileFrom > 'h' ||
        fileTo   < 'a' || fileTo   > 'h' ||
        rankFrom < '1' || rankFrom > '8' ||
        rankTo   < '1' || rankTo   > '8') {

            std::cout << "Supplied move is illegal (out of board range): "
                    << fileFrom << rankFrom
                    << fileTo << rankTo << "\n";

            this->initialised = false;
            return;
        }

        PIECE_TYPE promotionType;
        switch(promotion) {
            case 'n': {
                promotionType = KNIGHT;
                break;
            } case 'b': {
                promotionType = BISHOP;
                break;
            } case 'q': {
                promotionType = QUEEN;
                break;
            } case 'r': {
                promotionType = ROOK;
                break;
            } default: {
                promotionType = P_NONE;
                break;
            }
        }

        init(from, to, promotionType, firstMove);
    }

    void init(Position from, Position to, PIECE_TYPE promotion = P_NONE, bool firstMove = false) {
        

        if(from.column >= BITBOARD_SIZE || from.row >= BITBOARD_SIZE || to.column >= BITBOARD_SIZE || to.row >= BITBOARD_SIZE) {
            std::cout << "Supplied move is illegal (out of board range): " << 'a' + from.column << '8' - from.row << 'a' + to.column << '8' - to.row << "\n";
            this->initialised = false;
            return;
        }

        auto [type, colour] = board.piece_at(from);

        if(type == P_NONE) {
            std::cout << "No piece at square: "
                    << static_cast<char>('a' + from.column)
                    << static_cast<char>('8' - from.row)
                    << "\n";
            this->initialised = false;
        }

        this->firstMove = firstMove;
        this->from = from;
        this->to = to;
        this->promotion = promotion;

        this->type = type;
        this->colour = colour;

        this->initialised = true;
        return;
    }

    bool make(void) {

        if(!this->initialised) {
            std::cout << "Move incorrectly initialised\n";
            return false;
        }

        if(!this->is_valid()) {
            return false;
        }

        auto [type, colour] = this->board.piece_at(this->to);
        
        if(type != P_NONE) {
            this->board.remove_piece(type, colour, this->to);
        }

        this->captured = type;

        board.move_piece(this->type, this->colour, this->from, this->to);
        return true;
    }

    PIECE_TYPE get_captured(void) {
        return this->captured;
    }

    bool is_valid(void) {

        if(!this->initialised) {
            std::cout << "Move incorrectly initialised\n";
            return false;
        }


        switch(type) {
            case PAWN: {



                break;
            } case BISHOP: {

                break;
            } case KNIGHT: {

                break;
            } case ROOK: {

                break;
            } case QUEEN: {

                break;
            } case KING: {

                break;

            } case P_NONE: {

                break;
            } default: {
                std::cout << "Unrecognised piece\n";
                return false;
                break;
            }
        }
        return true;
    }

};

