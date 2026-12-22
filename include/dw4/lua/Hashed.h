#ifndef DW4_LUA_HASHED_H
#define DW4_LUA_HASHED_H

#include "dw4/core/igMemory.h"
#include <string.h>

/* An intrusive hash table: an entry of T joins the table as it is built and
 * leaves it when destroyed. The table holds 1 << pow buckets at least, doubles when it has more entries than buckets
 * and halves when it has fewer than half as many, but never while an iterator walks it. */
template <class T, unsigned int pow>
class Hashed {
public:
    Hashed() : _hash(0), _nextHashed(0), _prevHashed(0) {}
    Hashed(unsigned int hash) : _hash(hash), _nextHashed(0), _prevHashed(0) { addToTable(); }
    ~Hashed() { removeFromTable(); }
    void addToTable();
    void addToTable(unsigned int hash) { _hash = hash; addToTable(); }
    void removeFromTable();

    class BaseIterator {
    protected:
        unsigned int _count;
        BaseIterator() : _count(_Count) { _NumIterators++; }
        ~BaseIterator() {
            _NumIterators--;
            if (_count != _Count)
                checkSize();
        }
    };

    /* The entries of one bucket. */
    class Iterator : public BaseIterator {
        T *_cur;
    public:
        inline Iterator(unsigned int hash) { _cur = _Table ? _Table[hashIndex(hash, _Size, _Pow)] : 0; }
        inline Iterator &operator++() { _cur = _cur->_nextHashed; return *this; }
        inline Iterator &operator++(int) { _cur = _cur->_nextHashed; return *this; }
        inline operator T *() { return _cur; }
        inline operator bool() { return _cur != 0; }
    };

    /* Every entry of the table. */
    class AllIterator : public BaseIterator {
        T *_cur;
        unsigned int _i;
        void next() {
            _cur = _cur->_nextHashed;
            if (_cur)
                return;
            while (!_cur && _i < _Size)
                _cur = _Table[_i++];
        }
    public:
        AllIterator() : _cur(0), _i(0) {
            while (!_cur && _i < _Size && _Table)
                _cur = _Table[_i++];
        }
        AllIterator &operator++() { next(); return *this; }
        AllIterator &operator++(int) { next(); return *this; }
        operator T *() { return _cur; }
        operator bool() { return _cur != 0; }
    };

    static unsigned int _Pow;
    static unsigned int _Size;
    static unsigned int _Count;
    static T **_Table;
    static int _NumIterators;
    unsigned int _hash;
    T *_nextHashed, *_prevHashed;

    inline static unsigned int hashIndex(unsigned int h, unsigned int s, unsigned int p) { return (h ^ (h >> p)) & (s - 1); }
    static void checkSize();
    void addToTable(T **table, unsigned int size, unsigned int p);
    unsigned int hashIndex() { return hashIndex(_hash, _Size, _Pow); }
};

template <class T, unsigned int pow> unsigned int Hashed<T, pow>::_Pow = pow;
template <class T, unsigned int pow> unsigned int Hashed<T, pow>::_Size = 1 << pow;
template <class T, unsigned int pow> unsigned int Hashed<T, pow>::_Count = 0;
template <class T, unsigned int pow> T **Hashed<T, pow>::_Table = 0;
template <class T, unsigned int pow> int Hashed<T, pow>::_NumIterators = 0;

template <class T, unsigned int pow>
void Hashed<T, pow>::removeFromTable()
{
    if (_nextHashed)
        _nextHashed->_prevHashed = _prevHashed;
    if (_prevHashed)
        _prevHashed->_nextHashed = _nextHashed;
    else {
        unsigned int i = hashIndex();
        if (_Table[i] == (T *)this)
            _Table[i] = _nextHashed;
        else
            return; /* it was in no table */
    }
    _Count--;
    checkSize();
}

template <class T, unsigned int pow>
void Hashed<T, pow>::addToTable()
{
    checkSize();
    addToTable(_Table, _Size, _Pow);
    _Count++;
}

/* Puts the entry at the head of its chain in a table of `size` = 2 to the power `p` chains. */
template <class T, unsigned int pow>
void Hashed<T, pow>::addToTable(T *table[], unsigned int size, unsigned int p)
{
    unsigned int i = hashIndex(_hash, size, p);
    _nextHashed = table[i];
    if (table[i])
        table[i]->_prevHashed = (T *)this;
    _prevHashed = 0;
    table[i] = (T *)this;
}

template <class T, unsigned int pow>
void Hashed<T, pow>::checkSize()
{
    if (!_Table) {
        _Table = (T **)Gap::Core::igMemory::igMalloc(_Size * sizeof(T *));
        memset(_Table, 0, sizeof(T *) * _Size);
        return;
    }
    if (_NumIterators)
        return;
    if (!_Count) {
        Gap::Core::igMemory::igFree(_Table);
        _Table = 0;
        _Size = 1 << pow;
        return;
    }
    unsigned int newPow = _Pow;
    if (_Count > _Size)
        newPow++;
    else if (_Count < _Size / 2 && _Pow > pow)
        newPow--;
    if (newPow == _Pow)
        return;
    unsigned int newSize = (unsigned int)1 << newPow;
    T **newTable = (T **)Gap::Core::igMemory::igMalloc(newSize * sizeof(T *));
    memset(newTable, 0, sizeof(T *) * newSize);
    for (unsigned int i = 0; i < _Size; i++) {
        for (T *t = _Table[i]; t;) {
            T *next = t->_nextHashed;
            t->addToTable(newTable, newSize, newPow);
            t = next;
        }
    }
    _Size = newSize;
    _Pow = newPow;
    Gap::Core::igMemory::igFree(_Table);
    _Table = newTable;
}

inline unsigned int hashString(const char *str, int len, unsigned int hash)
{
    while (len--)
        hash = (hash << 5) + (hash << 2) + hash + *str++;
    return hash;
}

inline unsigned int hashString(const char *str, unsigned int hash = 0) { return hashString(str, (int)strlen(str), hash); }

/* The hash of a name that belongs to something: `v` is the owner's address, so that the same name of two
 * owners has two hashes. */
inline unsigned int hashVoidString(void *v, const char *str) { return hashString(str) ^ (unsigned int)v; }

#endif
