#pragma once
#include <cstring>

class Block {
protected:
    char shape[4][4];
    char type;
    int id;

public:
    Block(int blockId, char t) : id(blockId), type(t) {
        std::memset(shape, ' ', sizeof(shape));
    }

    virtual ~Block() {}

    int getId() const { return id; }
    char getType() const { return type; }
    char getCell(int r, int c) const { return shape[r][c]; }

    void copyShapeTo(char dest[4][4]) const {
        std::memcpy(dest, shape, 16);
    }

    void setShapeFrom(const char src[4][4]) {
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
    virtual Block* clone() const = 0;
};

class IBlock : public Block {
public:
    IBlock() : Block(0, 'I') { resetOrientation(); }
    void resetOrientation() override {
        std::memset(shape, ' ', sizeof(shape));
        shape[0][1] = shape[1][1] = shape[2][1] = shape[3][1] = 'I';
    }
    Block* clone() const override { return new IBlock(*this); }
};

class OBlock : public Block {
public:
    OBlock() : Block(1, 'O') { resetOrientation(); }
    void resetOrientation() override {
        std::memset(shape, ' ', sizeof(shape));
        shape[1][1] = shape[1][2] = shape[2][1] = shape[2][2] = 'O';
    }
    
    void rotate() override {}
    Block* clone() const override { return new OBlock(*this); }
};

class TBlock : public Block {
public:
    TBlock() : Block(2, 'T') { resetOrientation(); }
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
    Block* clone() const override { return new TBlock(*this); }
};

class SBlock : public Block {
public:
    SBlock() : Block(3, 'S') { resetOrientation(); }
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
    Block* clone() const override { return new SBlock(*this); }
};

class ZBlock : public Block {
public:
    ZBlock() : Block(4, 'Z') { resetOrientation(); }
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
    Block* clone() const override { return new ZBlock(*this); }
};

class JBlock : public Block {
public:
    JBlock() : Block(5, 'J') { resetOrientation(); }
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
    Block* clone() const override { return new JBlock(*this); }
};

class LBlock : public Block {
public:
    LBlock() : Block(6, 'L') { resetOrientation(); }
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
    Block* clone() const override { return new LBlock(*this); }
};

inline Block* createBlockById(int id) {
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