/* reflected.h comes first, outside the guard: it reads this header itself, just before the first converted class
 * deriving from the kit's template, so the template follows its parent igDataList there whichever header a
 * unit names first. */
#include "dw4/support/reflected.h"
#ifndef DW4_IGTDATALIST_H
#define DW4_IGTDATALIST_H
#include "dw4/core/igResult.h"

namespace Gap {
namespace Core {

/* The kit's typed list (alchemy-kit_202309 igCore/igTDataList.h): igDataList's storage read as an array of T,
 * with the item size its services take. */
template <class T> class igTDataList : public igDataList {
private:
    typedef igDataList Parent;
    inline T *getArrayInternal() const { return (T *)_data; }
public:
    inline int getCapacity() const { return _capacity; }
    inline void setCapacity(int newCapacity) {
        if (newCapacity >= _count) {
            Parent::setCapacity(newCapacity, sizeof(T));
        }
    }
    inline void setCapacityToCount() {
        if (_capacity > _count) {
            Parent::setCapacity(_count, sizeof(T));
        }
    }
    inline void setCount(int newCount) {
        if (!(newCount >= 0)) {
            return;
        }
        if (newCount <= _capacity) {
            _count = newCount;
            return;
        }
        Parent::resizeAndSetCount(newCount, sizeof(T));
    }
    inline const T *getArray() const { return (const T *)_data; }
    inline void concatenate(const igTDataList<T> *list) {
        if (sizeof(T) == 4) {
            Parent::append4(list->_count, list->_data);
        } else {
            Parent::append(list->_count, list->_data, sizeof(T));
        }
    }
    inline void append(int numItems, const T *items) {
        if (sizeof(T) == 4) {
            Parent::append4(numItems, (const unsigned char *)items);
        } else {
            Parent::append(numItems, (const unsigned char *)items, sizeof(T));
        }
    }
    inline void append(const T &item) {
        const int count = _count;
        if (count < _capacity) {
            _count = getCount() + 1; /* the kit writes _count++; retail reads the count again */
        } else {
            Parent::resizeAndSetCount(count + 1, sizeof(T));
        }
        getArrayInternal()[count] = item;
    }
    inline T &get(int index) const { return getArrayInternal()[index]; }
    inline T &getLast() const { return get(getCount() - 1); }
    inline void set(int index, const T &value) {
        if (!(_count != 0)) {
            return;
        }
        if (!((index >= 0) && (index < _count))) {
            return;
        }
        getArrayInternal()[index] = value;
    }
    inline void setAll(const T &value) {
        const int count = getCount();
        T *array = getArrayInternal();
        for (int i = 0; i < count; i++) {
            array[i] = value;
        }
    }
    inline void swap(int index1, int index2) {
        if (!(_count != 0)) {
            return;
        }
        if (!((index1 >= 0) && (index1 < _count))) {
            return;
        }
        if (!((index2 >= 0) && (index2 < _count))) {
            return;
        }
        T *data = getArrayInternal();
        const T tmp = data[index1];
        /* matching construct: variant sweep — the second element is read as const, the type a caller's compare through a
         * const reference reads it in, so it reuses the compare's load; the plain read of the first does not */
        const T &other = data[index2];
        data[index1] = other;
        data[index2] = tmp;
    }
    inline void insert(int index, int numItems, const T *items) {
        if (sizeof(T) == 4) {
            Parent::insert4(index, numItems, (const unsigned char *)items);
        } else {
            Parent::insert(index, numItems, (const unsigned char *)items, sizeof(T));
        }
    }
    inline void insert(int index, const T &item) { insert(index, 1, &item); }
    inline void remove(int index) {
        if (sizeof(T) == 4) {
            Parent::remove4(index);
        } else {
            Parent::remove(index, sizeof(T));
        }
    }
    inline void removeLast() { remove(getCount() - 1); }
    inline void removeAll() { _count = 0; }
    inline bool isEmpty() const { return (_count == 0); }
    inline int find(const T &value, int startIndex = 0) const {
        const int count = _count;
        for (int i = startIndex; i < count; i++) {
            if (value == getArray()[i]) {
                return i;
            }
        }
        return -1;
    }
    inline igResult removeByValue(const T &value, int startIndex = 0) {
        const int index = find(value, startIndex);
        if (index >= 0) {
            remove(index);
            return g_resultSuccess;
        }
        return g_resultFailure;
    }
    /* The sorted members keep, and expect, the items in ascending order. */
    inline int sortedFind(const T &value) const {
        int left, right, middle;
        T curVal;
        left = middle = 0;
        right = _count - 1;
        while (left < right) {
            middle = (left + right) >> 1;
            curVal = getArray()[middle];
            if (curVal < value) {
                left = middle + 1;
            } else if (curVal > value) {
                right = middle - 1;
            } else {
                return middle;
            }
        }
        if (_count == 0) {
            return -1;
        }
        curVal = getArray()[left];
        if ((value < curVal) || (value > curVal)) {
            return -1;
        }
        return left;
    }
    inline int sortedFind(const T &value, igCompareFunction *compare) const {
        if (sizeof(T) == 4) {
            return Parent::sortedFind4((const unsigned char *)&value, compare);
        }
        return Parent::sortedFind((const unsigned char *)&value, compare, sizeof(T));
    }
    /* DW4 has the word list's search only. */
    inline int binaryInsert(const T &value, igCompareFunction *compare) const {
        return Parent::binaryInsert4((const unsigned char *)&value, compare);
    }
    inline int sortedAdd(const T &item, igCompareFunction *compare) {
        const int index = binaryInsert(item, compare);
        insert(index, item);
        return index;
    }
    inline int sortedAdd(const T &item) {
        const int index = binaryInsert(item);
        insert(index, item);
        return index;
    }
    inline int sortedAddUnique(const T &item) {
        const int index = binaryInsert(item);
        if ((index == _count) || (getArray()[index] != item)) {
            insert(index, item);
        }
        return index;
    }
    inline igResult sortedRemoveByValue(const T &value) {
        const int index = sortedFind(value);
        if (index >= 0) {
            remove(index);
            return g_resultSuccess;
        }
        return g_resultFailure;
    }
    inline virtual void trimCapacity() { setCapacityToCount(); }
    inline virtual int getElementSize() const { return sizeof(T); }
private:
    int binaryInsert(const T &value) const;
};

/* The index of the first item not below value: where it stands, or where it goes. */
template <class T> int igTDataList<T>::binaryInsert(const T &value) const {
    int left, right, middle;
    T curVal;
    left = middle = 0;
    right = _count - 1;
    while (left < right) {
        middle = (left + right) >> 1;
        curVal = getArray()[middle];
        if (curVal < value) {
            left = middle + 1;
        } else if (curVal > value) {
            right = middle - 1;
        } else {
            return middle;
        }
    }
    if (_count == 0) {
        return 0;
    }
    if (getArray()[left] < value) {
        return left + 1;
    }
    return left;
}
}
}

/* A typed igDataList: the igObject header, then the count, capacity and element array. */
template <class T> class igTDataList : public igObject {
public:
    int _count;
    int _capacity;
    T *_data;
    int count() const { return _count; }
    int capacity() const { return _capacity; }
    const int &getCount() const { return _count; }
    T get(int index) const { return _data[index]; }
    T &operator[](int index) { return _data[index]; }
    void set(int index, const T *value) { _data[index] = *value; }
    /* the kit's setCount (alchemy-kit_202309 igCore/igTDataList.h), without its negative-count assert */
    void setCount(int newCount) {
        if (newCount <= _capacity) {
            _count = newCount;
            return;
        }
        ((Gap::Core::igDataList *)this)->resizeAndSetCount(newCount, sizeof(T));
    }
    int find(T v, int start = 0) const {
        int i;
        int n = _count;
        for (i = start; i < n; i++) {
            const T *p = &v;
            if (*p == _data[i]) return i;
        }
        return -1;
    }
    int sortedFind(const T *item) const {
        /* matching construct: declaration-order search — the order of these locals */
        int lo;
        int hi;
        T key;
        int n;
        int mid;
        const T *p;
        T e;
        T value;
        value = *item;
        p = &value;
        lo = 0;
        n = _count;
        key = *p;
        hi = n - 1;
        while (lo < hi) {
            mid = (lo + hi) >> 1;
            e = _data[mid];
            if (e < key) {
                lo = mid + 1;
            } else if (key < e) {
                hi = mid - 1;
            } else {
                return mid;
            }
        }
        if (n == 0) {
            return -1;
        }
        e = _data[lo];
        if (value < e || e < value) {
            return -1;
        }
        return lo;
    }
    /* sortedFind for a key passed by reference: the key is copied into a local whose address is
     * taken, so a by-value argument stays in its own stack slot, read before the loop and again
     * after it (Gap::igItemInterface::vfunc_29). */
    int sortedIndex(const T &item) const {
        T value;
        int lo;
        int hi;
        T key;
        int n;
        int mid;
        const T *p;
        T e;
        value = item;
        p = &value;
        lo = 0;
        n = _count;
        key = *p;
        hi = n - 1;
        while (lo < hi) {
            mid = (lo + hi) >> 1;
            e = _data[mid];
            if (e < key) {
                lo = mid + 1;
            } else if (key < e) {
                hi = mid - 1;
            } else {
                return mid;
            }
        }
        if (n == 0) {
            return -1;
        }
        e = _data[lo];
        if (value < e || e < value) {
            return -1;
        }
        return lo;
    }
    void append(T v) {
        int n = count();
        if (n < _capacity) {
            _count = _count + 1;
        } else {
            ((Gap::Core::igDataList *)this)->resizeAndSetCount(n + 1, sizeof(T));
        }
        const T *p = &v;
        _data[n] = *p;
    }
};

#endif
