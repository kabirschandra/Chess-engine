#pragma once
#include <string>
#include <array>
#include "piece_colour.h++"
#include "piece_type.h++"


namespace PieceSymbol {

    std::string get_char(PIECE_TYPE type, PIECE_COLOUR colour) {

        std::string ret = "";

        switch(type) {
            case PAWN: {

                ret.push_back('p');
                break;
            } case BISHOP: {

                ret.push_back('b');
                break;
            } case KNIGHT: {

                ret.push_back('n');
                break;
            } case ROOK: {

                ret.push_back('r');
                break;
            } case QUEEN: {

                ret.push_back('q');
                break;
            } case KING: {

                ret.push_back('k');
                break;

            } case P_NONE: {

                ret.push_back('-');
                break;
            } default: {
                ret.push_back('?');
                break;
            }
        }

        if(type != P_NONE) {
            if(colour == WHITE) {
                ret.push_back('w');
            } else {
                ret.push_back('b');
            }

        } else {
            ret.push_back('-');
        }


        return ret;
    }

};


