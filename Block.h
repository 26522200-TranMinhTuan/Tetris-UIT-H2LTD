#pragma once
#include <cstring>
#include <cstdlib>

// Lop co so truu tuong (Abstract Base Class) dai dien cho 7 khoi Tetromino.
// Ap dung tinh da hinh (Polymorphism) qua ham ao thuan tuy rotate() va getColor()/getType().
class Blocks {
protected:
    char shape[4][4];
    char type;
    int id;

public:
    Blocks(int blockId = 0, char t = ' ') : id(blockId), type(t) {
        std::memset(shape, ' ', sizeof(shape));
    }

    virtual ~Blocks() {}

    int getId() const { return id; }
    char getType() const { return type; }
    char getCell(int r, int c) const { return shape[r][c]; }

    // Kiem tra toa do cuc bo (row, col) co nam trong ma tran 4x4 cua khoi gach hay khong
    static bool isValidMatrixIndex(int row, int col) {
        return row >= 0 && row < 4 && col >= 0 && col < 4;
    }
    
    void getShape(char dest[4][4]) const {
        std::memcpy(dest, shape, 16);
    }

    void setShape(const char src[4][4]) {
        std::memcpy(shape, src, 16);
    }

    virtual void rotate() {
        char temp[4][4];
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                temp[j][3 - i] = shape[i][j];
            }
        }
        std::memcpy(shape, temp, sizeof(shape));
    }

    virtual void resetOrientation() = 0;
    virtual Blocks* clone() const = 0;
};

class IBlock : public Blocks {
public:
    IBlock() : Blocks(0, 'I') { resetOrientation(); }

    void resetOrientation() override {
        std::memset(shape, ' ', sizeof(shape));
        shape[0][1] = shape[1][1] = shape[2][1] = shape[3][1] = 'I';
    }

    Blocks* clone() const override { return new IBlock(*this); }
};

class OBlock : public Blocks {
public:
    OBlock() : Blocks(1, 'O') { resetOrientation(); }

    void resetOrientation() override {
        std::memset(shape, ' ', sizeof(shape));
        shape[1][1] = shape[1][2] = shape[2][1] = shape[2][2] = 'O';
    }

    void rotate() override {}

    Blocks* clone() const override { return new OBlock(*this); }
};

class TBlock : public Blocks {
public:
    TBlock() : Blocks(2, 'T') { resetOrientation(); }

    void resetOrientation() override {
        std::memset(shape, ' ', sizeof(shape));
        shape[1][1] = 'T';
        shape[2][0] = shape[2][1] = shape[2][2] = 'T';
    }

    void rotate() override {
        char temp[4][4];
        std::memset(temp, ' ', sizeof(temp));
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                temp[j][2 - i] = shape[i][j];
            }
        }
        std::memcpy(shape, temp, sizeof(shape));
    }

    Blocks* clone() const override { return new TBlock(*this); }
};

class SBlock : public Blocks {
public:
    SBlock() : Blocks(3, 'S') { resetOrientation(); }

    void resetOrientation() override {
        std::memset(shape, ' ', sizeof(shape));
        shape[1][1] = shape[1][2] = 'S';
        shape[2][0] = shape[2][1] = 'S';
    }

    void rotate() override {
        char temp[4][4];
        std::memset(temp, ' ', sizeof(temp));
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                temp[j][2 - i] = shape[i][j];
            }
        }
        std::memcpy(shape, temp, sizeof(shape));
    }

    Blocks* clone() const override { return new SBlock(*this); }
};

class ZBlock : public Blocks {
public:
    ZBlock() : Blocks(4, 'Z') { resetOrientation(); }

    void resetOrientation() override {
        std::memset(shape, ' ', sizeof(shape));
        shape[1][0] = shape[1][1] = 'Z';
        shape[2][1] = shape[2][2] = 'Z';
    }

    void rotate() override {
        char temp[4][4];
        std::memset(temp, ' ', sizeof(temp));
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                temp[j][2 - i] = shape[i][j];
            }
        }
        std::memcpy(shape, temp, sizeof(shape));
    }

    Blocks* clone() const override { return new ZBlock(*this); }
};

class JBlock : public Blocks {
public:
    JBlock() : Blocks(5, 'J') { resetOrientation(); }

    void resetOrientation() override {
        std::memset(shape, ' ', sizeof(shape));
        shape[1][0] = 'J';
        shape[2][0] = shape[2][1] = shape[2][2] = 'J';
    }

    void rotate() override {
        char temp[4][4];
        std::memset(temp, ' ', sizeof(temp));
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                temp[j][2 - i] = shape[i][j];
            }
        }
        std::memcpy(shape, temp, sizeof(shape));
    }

    Blocks* clone() const override { return new JBlock(*this); }
};

class LBlock : public Blocks {
public:
    LBlock() : Blocks(6, 'L') { resetOrientation(); }

    void resetOrientation() override {
        std::memset(shape, ' ', sizeof(shape));
        shape[1][2] = 'L';
        shape[2][0] = shape[2][1] = shape[2][2] = 'L';
    }

    void rotate() override {
        char temp[4][4];
        std::memset(temp, ' ', sizeof(temp));
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                temp[j][2 - i] = shape[i][j];
            }
        }
        std::memcpy(shape, temp, sizeof(shape));
    }

    Blocks* clone() const override { return new LBlock(*this); }
};

inline Blocks* createBlockById(int id) {
    switch (id) {
        case 0: return new IBlock();
        case 1: return new OBlock();
        case 2: return new TBlock();
        case 3: return new SBlock();
        case 4: return new ZBlock();
        case 5: return new JBlock();
        default: return new LBlock();
    }
}

inline Blocks* createRandomBlock() {
    return createBlockById(std::rand() % 7);
}