#include "Nonogram.h"
#include <istream>
using namespace std;

Nonogram::Nonogram() :
    cells(NULL), rows(NULL), columns(NULL), height(0), width(0)
{
}

Nonogram::Nonogram(Nonogram const & other) :
    height(other.height), width(other.width)
{
    create();
    for (unsigned int i = 0; i < height; i++) {
        for (unsigned int j = 0; j < width; j++) {
            cells[i][j] = other.cells[i][j];
        }

        rows[i] = new GroupHints(*other.rows[i]);
    }

    for (unsigned int j = 0; j < width; j++) {
        columns[j] = new GroupHints(*other.columns[j]);
    }
}

Nonogram::Nonogram(unsigned int height, unsigned int width) :
    height(height), width(width)
{
    create();
    for (unsigned int i = 0; i < height; i++) {
        rows[i] = new GroupHints(width / 2);
    }

    for (unsigned int j = 0; j < width; j++) {
        columns[j] = new GroupHints(height / 2);
    }
}

Nonogram::Nonogram(istream & stream) {
    stream >> height;
    stream >> width;
    create();

    char pixel;
    unsigned int prefilledSize = 0;
    for (unsigned int i = 0; i < height; i++) {
        for (unsigned int j = 0; j < width; j++) {
            stream >> pixel;
            cells[i][j] = (CellState)pixel;
        }

        rows[i] = new GroupHints(prefilledSize);
    }

    for (unsigned int j = 0; j < width; j++) {
        for (unsigned int i = 0; i < height; i++) {
        }

        columns[j] = new GroupHints(prefilledSize);
    }
    
    fillHints();
}

Nonogram::~Nonogram() {
    destroy();
}

void Nonogram::create() {
    // This does not fully instatiate the object.
    // The constructor must take care to create the individual group hints 
    // and initialize the cell states correctly.
    cells = new CellState*[height];
    rows = new GroupHints*[height];
    columns = new GroupHints*[width];
    for (unsigned int i = 0; i < height; i++) {
        cells[i] = new CellState[width];
    }
    clearCells();
}

void Nonogram::clearCells() {
    for (unsigned int i = 0; i < height; i++) {
        for (unsigned int j = 0; j < width; j++) {
            cells[i][j] = UNKNOWN;
        }
    }
}

void Nonogram::fillHints() {
    unsigned int hintSize = 0;
    for (unsigned int i = 0; i < height; i++) {
        hintSize = 0;
        for (unsigned int j = 0; j < width; j++) {
            trackHints(i, j, hintSize, rows[i]);
        }
        rows[i]->add(hintSize);
    }
    
    for (unsigned int j = 0; j < width; j++) {
        hintSize = 0;
        for (unsigned int i = 0; i < height; i++) {
            trackHints(i, j, hintSize, columns[j]);
        }
        columns[j]->add(hintSize);
    }
}

void Nonogram::trackHints(unsigned int i, unsigned int j,
    unsigned int & hintSize, GroupHints* group)
{
    if (cells[i][j] == WHITE) {
        group->add(hintSize);
        hintSize = 0;
    }
    else if (cells[i][j] == BLACK) {
        hintSize++;
    }
}

void Nonogram::destroy() {
    if (cells != NULL) {
        for (unsigned int i = 0; i < height; i++) {
            delete[] cells[i];
            delete rows[i];
        }
        for (unsigned int j = 0; j < width; j++) {
            delete columns[j];
        }
        delete[] cells;
        delete[] rows;
        delete[] columns;
    }
}

unsigned int Nonogram::getHeight() const {
    return height;
}

unsigned int Nonogram::getWidth() const {
    return width;
}

CellState Nonogram::getCell(unsigned int i, unsigned int j) const {
    if (i >= height || j >= width) {
        return UNKNOWN;
    }
    return cells[i][j];
}

GroupHints const * Nonogram::getRowHints(unsigned int index) const {
    if (index >= height) {
        return NULL;
    }
    return rows[index];
}

GroupHints const * Nonogram::getColumnHints(unsigned int index) const {
    if (index >= width) {
        return NULL;
    }
    return columns[index];
}
