#ifndef HINTS_H
#define HINTS_H

class SizeHint {
    friend class GroupHints;

    public:
        SizeHint();
        SizeHint(unsigned int size);
        SizeHint* getNext();
    private:
        unsigned int size;
        SizeHint* next;
        SizeHint* previous;
};

// TODO: Iterators
class GroupHints {
    public:
        GroupHints();
        GroupHints(unsigned int prefilledLength);
        GroupHints(GroupHints const & other);
        ~GroupHints();
        void add(unsigned int sizeHint);
        unsigned int getHintFromIndex(unsigned int index) const;
        unsigned int getHintCount() const;
    protected:
        void setPrefilledLength(unsigned int prefilledLength);
        void appendHint(unsigned int sizeHint);
    private:
        SizeHint* first;
        SizeHint* last;

        SizeHint** indexedHints;
        unsigned int indexedLength;
        unsigned int hintCount;
};

#endif
