#pragma once
#include <vector>
#include <iostream>
#include <array>
#include <cstdint>
#include "piece_colour.h++"
#include "piece_type.h++"
#include "position.h++"
constexpr uint8_t BITBOARD_SIZE = 8;

class BitBoard {

    private:
    std::array<uint8_t, BITBOARD_SIZE> bitBoard = {};

    public:
    BitBoard() {}

    uint8_t read_bit(uint8_t bit, uint8_t idx) {
        return (bit >> idx) & 1U;
    }

    void set_bit(uint8_t &bit, uint8_t idx, uint8_t value) {

    if(value) {
        bit |= (1U << idx);

    } else {
        bit &= ~(1U << idx);
    }
        return;
    }

    uint8_t get_size(void) {
        return BITBOARD_SIZE;
    }

    void display(void) {

        std::cout << "\n";
        char rank = '8';

        for(uint8_t row : this->bitBoard) {

            std::cout << rank << "  ";
            rank--;

            for(uint8_t i = 0; i < 8; i++) {
                uint8_t bit = this->read_bit(row, i);

                std::cout << static_cast<int>(bit) << " ";
            }            

            std::cout << "\n";
        }
        char file = 'a';
        std::cout << "\n   ";
        for(uint8_t i = 0; i < BITBOARD_SIZE; i++) {
            std::cout << file << " ";
            file++;
        }
        std::cout << "\n\n";

        return;
    }
    
    void place_piece(Position pos) {

        uint8_t &row = this->bitBoard[pos.row];
        set_bit(row, pos.column, 1);

        return;
    }

    void remove_piece(Position pos) {

        uint8_t &row = this->bitBoard[pos.row];
        set_bit(row, pos.column, 0);

        return;
    }

    void move_piece(Position from, Position to) {

        this->place_piece(to);
        this->remove_piece(from);

        return;
    }

    uint8_t read_piece(Position pos) {

        uint8_t &row =this->bitBoard[pos.row];
        return this->read_bit(row, pos.column);
    }

};

