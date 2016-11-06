#include "Nonogram.h"
#include "Hints.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>
using namespace std;

const unsigned int RULER_SPACING = 5;

string makeRuler(unsigned int length, unsigned int multiplier = 1) {
    string part = string(RULER_SPACING * multiplier - 1, '-') + '+';
    string ruler = "";
    for (unsigned int i = 0; i < length / RULER_SPACING; i++) {
        ruler += part;
    }
    if (length % RULER_SPACING != 0) {
        ruler += string(length % RULER_SPACING * multiplier - 1, '-') + '+';
    }
    return ruler;
}

int main(int argc, char** argv) {
    Nonogram* nonogram;
    int height, width;
    if (argc > 1) {
        height = atoi(argv[1]);
        if (argc > 2) {
            width = atoi(argv[2]);
        }
        else {
            cerr << "Usage: " << argv[0] << " [height width]" << endl;
            return 1;
        }
        nonogram = new Nonogram(height, width);
    }
    else {
        cout << "Format:\nheight width\npixels" << endl;
        nonogram = new Nonogram(cin);
    }

    //nonogram.clearCells();
    unsigned int maximumColumnHintSize = 0;
    for (unsigned int j = 0; j < nonogram->getWidth(); j++) {
        maximumColumnHintSize = max(maximumColumnHintSize,
            nonogram->getColumnHints(j)->getHintCount()
        );
    }
    unsigned int maximumRowHintSize = 0;
    for (unsigned int i = 0; i < nonogram->getHeight(); i++) {
        maximumRowHintSize = max(maximumRowHintSize,
            nonogram->getRowHints(i)->getHintCount()
        );
    }

    string columnHintPadding = string(maximumRowHintSize * 2 - 1, ' ');
    string ruler = makeRuler(maximumRowHintSize, 2) + makeRuler(nonogram->getWidth(), 2);
    // Column hints
    for (unsigned int i = 0; i < maximumColumnHintSize; i++) {
        cout << columnHintPadding;
        for (unsigned int j = 0; j < nonogram->getWidth(); j++) {
            if (j % RULER_SPACING == 0) {
                cout << "|";
            }
            else {
                cout << " ";
            }

            // TODO: Indexes are incorrectly offsetted...
            GroupHints const * columnHints = nonogram->getColumnHints(j);
            if (columnHints->getHintCount() >= maximumColumnHintSize - i) {
                cout << columnHints->getHintFromIndex(i);
            }
            else {
                cout << " ";
            }
        }
        cout << "|" << endl;
    }

    // Row hints and cells
    for (unsigned int i = 0; i < nonogram->getHeight(); i++) {
        if (i % RULER_SPACING == 0) {
            cout << ruler << endl;
        }

        // Row hints
        GroupHints const * rowHints = nonogram->getRowHints(i);
        for (unsigned int j = 0; j < maximumRowHintSize; j++) {
            if (j > 0) {
                cout << " ";
            }
            if (rowHints->getHintCount() >= maximumRowHintSize - j) {
                cout << rowHints->getHintFromIndex(j);
            }
            else {
                cout << " ";
            }
        }

        // Cells
        for (unsigned int j = 0; j < nonogram->getWidth(); j++) {
            if (j % RULER_SPACING == 0) {
                cout << "|";
            }
            else {
                cout << " ";
            }
            cout << (char)nonogram->getCell(i, j);
        }
        cout << "|" << endl;
    }
    cout << ruler << endl;

    delete nonogram;
}
