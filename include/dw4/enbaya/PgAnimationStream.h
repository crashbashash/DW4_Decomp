#ifndef DW4_ENBAYA_PGANIMATIONSTREAM_H
#define DW4_ENBAYA_PGANIMATIONSTREAM_H

/* A compressed animation as the engine holds it: every bone's rotation and translation at a fixed key rate. */
class PgAnimationStream {
public:
    virtual ~PgAnimationStream() {}
    virtual int getSize() = 0;
    virtual int getHeaderSize() = 0;
    virtual int getTrackCount() = 0;
    virtual float getDuration() = 0;    /* in seconds */
    virtual void reserved() = 0;
};

/* The header of a stream; its fourteen blocks of data follow it in the order the accessors chain in. The first
 * key, the changes of the deltas and the run lengths of the change mask are each split by the size of their
 * numbers: the codes say how large the next one is, and it is read from the block of that size. */
class PgAnimationStreamImp : public PgAnimationStream {
public:
    PgAnimationStreamImp();
    virtual ~PgAnimationStreamImp();
    virtual int getSize();
    virtual int getHeaderSize();
    virtual int getTrackCount();
    virtual float getDuration();
    virtual void reserved();

    static void *operator new(unsigned int size, void *memory);
    static void operator delete(void *memory);
    /* Makes a stream of the bytes at `memory`, in place; returns it. */
    static PgAnimationStreamImp *create(void *memory);

    int *getFirstKeyWords() { return (int *)_data; }
    int *getChangeWords() { return (int *)((char *)getFirstKeyWords() + _firstKeyWordsSize); }
    unsigned int *getRunWords() { return (unsigned int *)((char *)getChangeWords() + _changeWordsSize); }
    short *getFirstKeyShorts() { return (short *)((char *)getRunWords() + _runWordsSize); }
    short *getChangeShorts() { return (short *)((char *)getFirstKeyShorts() + _firstKeyShortsSize); }
    unsigned short *getRunShorts() { return (unsigned short *)((char *)getChangeShorts() + _changeShortsSize); }
    signed char *getFirstKeyCodes() { return (signed char *)getRunShorts() + _runShortsSize; }
    signed char *getFirstKeyBytes() { return getFirstKeyCodes() + _firstKeyCodesSize; }
    signed char *getChangeCodes() { return getFirstKeyBytes() + _firstKeyBytesSize; }
    signed char *getChangeNibbles() { return getChangeCodes() + _changeCodesSize; }
    signed char *getChangeBytes() { return getChangeNibbles() + _changeNibblesSize; }
    signed char *getRunCodes() { return getChangeBytes() + _changeBytesSize; }
    unsigned char *getRunBytes() { return (unsigned char *)getRunCodes() + _runCodesSize; }
    signed char *getChangeMasks() { return (signed char *)getRunBytes() + _runBytesSize; }

    int _trackCount;
    float _scale;                       /* the value of one step: twice the largest error allowed */
    float _duration;
    int _sampleRate;                    /* keys a second */
    /* The sizes of the blocks, in bytes. */
    int _firstKeyCodesSize;
    int _firstKeyBytesSize;
    int _firstKeyShortsSize;
    int _firstKeyWordsSize;
    int _changeCodesSize;
    int _changeNibblesSize;
    int _changeBytesSize;
    int _changeShortsSize;
    int _changeWordsSize;
    int _runCodesSize;
    int _runBytesSize;
    int _runShortsSize;
    int _runWordsSize;
    int _changeMasksSize;
    char *_data;                        /* the byte after this header */
};

#endif
