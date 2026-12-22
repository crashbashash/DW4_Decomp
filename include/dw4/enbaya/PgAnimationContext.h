#ifndef DW4_PGANIMATIONCONTEXT_H
#define DW4_PGANIMATIONCONTEXT_H

#include "dw4/enbaya/PgAnimationStream.h"

/* The numbers of a track's key, in the stream's order: the quaternion's four and the translation's three. */
#define PG_CHANNEL_COUNT 7

struct PgKeyframe {
    float quaternion[4];
    float translation[3];
    float time;                         /* in seconds */
};

/* One bone: the two keys around the current time, and the step between them in units of the stream's scale. */
struct PgTrackState {
    PgTrackState() {}

    PgKeyframe keys[2];
    float delta[PG_CHANNEL_COUNT];
    unsigned char changeMask;           /* bit n: delta[n] changes at the key being read */
};

/* Reads the first key's numbers. */
struct PgFirstKeyReader {
    PgFirstKeyReader() : codes(0), bytes(0), shorts(0), codeIndex(0) {}
    void set(signed char *newCodes, signed char *newBytes, short *newShorts, int *newWords) {
        codes = newCodes;
        bytes = newBytes;
        shorts = newShorts;
        words = newWords;
        codeIndex = 0;
    }
    int readNext();

    signed char *codes;
    signed char *bytes;
    short *shorts;
    int *words;
    signed char codeIndex;              /* which of the byte's four codes comes next */
    static int codeShifts[4];
};

/* Reads the changes of the deltas, in both directions. */
struct PgChangeReader {
    PgChangeReader() : codes(0), nibbles(0), bytes(0), shorts(0), codeIndex(0), nibbleIndex(0) {}
    void set(signed char *newCodes, signed char *newNibbles, signed char *newBytes, short *newShorts, int *newWords) {
        codes = newCodes;
        nibbles = newNibbles;
        bytes = newBytes;
        shorts = newShorts;
        words = newWords;
        codeIndex = 0;
        nibbleIndex = 0;
    }
    int readNext();
    int readPrevious();

    signed char *codes;
    signed char *nibbles;
    signed char *bytes;
    short *shorts;
    int *words;
    signed char codeIndex;
    signed char nibbleIndex;
    static int codeShifts[4];
    static int nibbleShifts[2];
    static const int codeValues[4];
    static const int nibbleValues[16];
};

/* Reads the run lengths of the change mask, in both directions. */
struct PgRunReader {
    PgRunReader() : codes(0), bytes(0), shorts(0), codeIndex(0) {}
    void set(signed char *newCodes, unsigned char *newBytes, unsigned short *newShorts, unsigned int *newWords) {
        codes = newCodes;
        bytes = newBytes;
        shorts = newShorts;
        words = newWords;
        codeIndex = 0;
    }
    int readNext();
    int readPrevious();

    signed char *codes;
    unsigned char *bytes;
    unsigned short *shorts;
    unsigned int *words;
    signed char codeIndex;
    static int codeShifts[4];
};

/* Where the decoder stands between two changes of the change mask: a run counts the channels, over all tracks and
 * keys, whose bit stays as it is. */
struct PgMaskRun {
    PgMaskRun() : remaining(-1), consumed(-1) {}
    void start(PgRunReader *reader);
    /* Bring the tracks' change masks from one key to the next, or to the one before. */
    void stepForward(PgTrackState *tracks, int trackCount, PgRunReader *reader);
    void stepBackward(PgTrackState *tracks, int trackCount, PgRunReader *reader);

    int remaining;
    int consumed;
};

/* The decoder of one playing animation. */
class PgAnimationContextImp {
public:
    /* Which way the mask runs were stepped last: turning round reads the run at hand once more. */
    enum Direction { DIRECTION_NONE, DIRECTION_FORWARD, DIRECTION_BACKWARD };

    /* The place a context of `size` bytes is built in: `memory` itself. */
    static void *place(unsigned int size, void *memory);
    /* matching construct: hand search — the call inside the inline operator keeps the loop that constructs the
     * track states */
    static void *operator new(unsigned int size, void *memory) { return place(size, memory); }
    /* The bytes a context for `trackCount` tracks takes. */
    static int getSize(int trackCount);
    /* Builds a context in `memory`, which is aligned to 16 bytes; returns it. */
    static PgAnimationContextImp *create(void *memory, int trackCount);

    /* Starts decoding `stream`. */
    void initialize(PgAnimationStreamImp *stream, unsigned char fastCache);
    /* The two keys around `time`, which the decoder moves to when it is outside the ones it has. */
    void getKeyframes(int track, float time, PgKeyframe **earlier, PgKeyframe **later);
    /* Called before the context moves, for a stream read from the fast cache; does nothing. */
    void loadFastCache();
    /* Called once a context whose tracks are in the fast cache was moved or read; does nothing. */
    void storeFastCache();

    int _key;                           /* the number of the later key */
    float _laterTime;
    float _earlierTime;
    PgAnimationStreamImp *_stream;
    PgTrackState *_tracks;
    int _streamSize;
    int _fastCache;                     /* the stream is read from the scratchpad */
    int _tracksSize;
    float _time;                        /* the time asked for last, -1 before the first */
    float _keyInterval;                 /* seconds from one key to the next */
    PgMaskRun _maskRun;
    signed char *_changeMasks;
    PgFirstKeyReader _firstKeyReader;
    PgChangeReader _changeReader;
    PgRunReader _runReader;
    /* Where the readers start. */
    signed char *_firstKeyCodes;
    signed char *_firstKeyBytes;
    short *_firstKeyShorts;
    int *_firstKeyWords;
    signed char *_changeCodes;
    signed char *_changeNibbles;
    signed char *_changeBytes;
    short *_changeShorts;
    int *_changeWords;
    signed char *_runCodes;
    unsigned char *_runBytes;
    unsigned short *_runShorts;
    unsigned int *_runWords;
    unsigned char _direction;
    unsigned char _laterKey;            /* the later one of a track's two keys */
    bool _tracksFitFastCache;
    bool _tracksInFastCache;
    int _unused;
    PgTrackState _trackStates[1];       /* as many as the context was built for */

private:
    PgAnimationContextImp();
    void resetReaders();
    float isBetweenKeys(float time) { return time <= _laterTime && time >= _earlierTime; }
    PgKeyframe *getLaterKey(int track);
    PgKeyframe *getEarlierKey(int track);
    void computeNextKeys(int trackCount, float scale, float time, int forward);
    void computeFirstKeys(int trackCount, float scale, signed char *changeMasks);
    void moveTo(float time);
    void readFirstKey(int trackCount, PgFirstKeyReader *reader);
    void addChanges(int trackCount, PgChangeReader *reader);
    void subtractChanges(int trackCount, PgChangeReader *reader);
    void relocateToFastCache();
};

#endif
