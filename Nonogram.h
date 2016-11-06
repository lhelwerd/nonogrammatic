#ifndef NONOGRAM_H
#define NONOGRAM_H

#include "Hints.h"
#include <istream>

enum CellState : char {
    UNKNOWN = '?',
    WHITE = '0',
    BLACK = '1'
};

class Nonogram {
    public:
        /** Create an empty Nonogram. */
        Nonogram();

        /** Create a Nonogram based on another one. */
        Nonogram(Nonogram const & other);

        /** Create an empty Nonogram of given `height` and `width`. */
        Nonogram(unsigned int height, unsigned int width);

        /** Create a Nonogram from an input stream `stream`. (TODO) */
        Nonogram(std::istream & stream);

        ~Nonogram();

        void clearCells();

        unsigned int getHeight() const;
        unsigned int getWidth() const;

        CellState getCell(unsigned int i, unsigned int j) const;

        GroupHints const * getRowHints(unsigned int index) const;
        GroupHints const * getColumnHints(unsigned int index) const;
    protected:
    private:
        void create();

        void destroy();

        void fillHints();
        void trackHints(unsigned int i, unsigned int j,
            unsigned int & hintSize, GroupHints* group);

        // Matrix of cells
        CellState** cells;

        // Linked list of group size hints per row/column
        GroupHints** rows;
        GroupHints** columns;

        unsigned int height;
        unsigned int width;
};

#endif
