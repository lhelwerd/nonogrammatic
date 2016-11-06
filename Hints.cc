#include "Hints.h"
#include <cstdlib>
using namespace std;

SizeHint::SizeHint() : size(0), next(NULL), previous(NULL) {
}

SizeHint::SizeHint(unsigned int size) :
    size(size), next(NULL), previous(NULL)
{
}

SizeHint* SizeHint::getNext() {
    return next;
}

GroupHints::GroupHints() :
    first(NULL), last(NULL), indexedHints(NULL), indexedLength(0),
    hintCount(0)
{
}

GroupHints::GroupHints(unsigned int prefilledLength) : GroupHints() {
    setPrefilledLength(prefilledLength);
}

GroupHints::GroupHints(GroupHints const & other) : GroupHints() {
    unsigned int prefilledLength = other.indexedLength;
    if (other.hintCount > prefilledLength) {
        prefilledLength = other.hintCount;
    }
    setPrefilledLength(prefilledLength);

    for (unsigned int i = 0; i < other.hintCount; i++) {
        add(other.getHintFromIndex(i));
    }
}

GroupHints::~GroupHints() {
    SizeHint* current = first;
    SizeHint* next = first;
    while (current != NULL) {
        next = current->next;
        delete current;
        current = next;
    }
    first = NULL;
    last = NULL;
    if (indexedHints != NULL) {
        delete[] indexedHints;
        indexedHints = NULL;
    }
}

void GroupHints::setPrefilledLength(unsigned int prefilledLength) {
    unsigned int oldPrefilledLength = indexedLength;
    if (indexedHints != NULL) {
        // Only destroy dynamic array, not the pointers in it.
        delete[] indexedHints;
    }

    indexedLength = prefilledLength;
    indexedHints = new SizeHint*[prefilledLength];
    SizeHint* current = first;
    for (unsigned int i = 0; i < oldPrefilledLength; i++) {
        if (current == NULL) {
            // cry
            return;
        }
        indexedHints[i] = current;
        current = current->next;
    }

    for (unsigned int i = oldPrefilledLength; i < prefilledLength; i++) {
        appendHint(0);
    }
}

void GroupHints::appendHint(unsigned int sizeHint) {
    SizeHint* hint = new SizeHint(sizeHint);
    hint->previous = last;
    if (last != NULL) {
        last->next = hint;
    }
    else {
        first = hint;
    }
    last = hint;
}

void GroupHints::add(unsigned int sizeHint) {
    if (sizeHint == 0) {
        return;
    }

    if (hintCount <= indexedLength) {
        for (unsigned int i = hintCount; i < indexedLength; i++) {
            if (indexedHints[i]->size == 0) {
                indexedHints[i]->size = sizeHint;
                hintCount++;
                return;
            }
        }
    }

    appendHint(sizeHint);
    hintCount++;
}

unsigned int GroupHints::getHintFromIndex(unsigned int index) const {
    if (index >= hintCount) {
        // Out of populated list (if also index > indexedLength, cry).
        return 0;
    }
    if (index < indexedLength) {
        // Already indexed, easy access.
        return indexedHints[index]->size;
    }

    // Search through the linked list. Attempt to start as close as 
    // possible to the index by using the last item in the indexed 
    // array or the final pointer of the linked list.
    // TODO: Once we start using iterators and stuff, we might also do 
    // something of the following: cache the pointer & index of the 
    // previous lookup and base ourselves on that if it is closer. 
    // Maybe the use of pointers makes this method quite useless...
    SizeHint* current = first;
    unsigned int currentIndex = 0;
    bool forward = true;
    if (indexedLength > 0) {
        currentIndex = indexedLength - 1;
        current = indexedHints[currentIndex];
    }
    if (hintCount - 1 - index < index - currentIndex) {
        currentIndex = hintCount - 1;
        current = last;
        forward = false;
    }

    // Move toward the index through the linked list.
    while (currentIndex != index) {
        if (forward) {
            current = current->next;
            currentIndex++;
        }
        else {
            current = current->previous;
            currentIndex--;
        }

        if (current == NULL) {
            // cry.
            return 0;
        }
    }

    return current->size;
}

unsigned int GroupHints::getHintCount() const {
    return hintCount;
}
