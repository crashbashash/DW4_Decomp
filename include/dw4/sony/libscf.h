/* libscf.h - the console's settings (Sony libscf.h): language, screen, sound output, time zone and the way dates and
 * times are written. Only the European version links this library. */
#ifndef DW4_SONY_LIBSCF_H
#define DW4_SONY_LIBSCF_H

#ifdef __cplusplus
extern "C" {
#endif

/* sceScfGetLanguage */
enum {
    SCE_JAPANESE_LANGUAGE,
    SCE_ENGLISH_LANGUAGE,
    SCE_FRENCH_LANGUAGE,
    SCE_SPANISH_LANGUAGE,
    SCE_GERMAN_LANGUAGE,
    SCE_ITALIAN_LANGUAGE,
    SCE_DUTCH_LANGUAGE,
    SCE_PORTUGUESE_LANGUAGE
};

/* The settings a development console (DTL-T10000) answers with; it has no settings menu of its own. */
typedef struct {
    short TimeZone; /* minutes from Greenwich */
    unsigned char Aspect;
    unsigned char DateNotation;
    unsigned char Language;
    unsigned char Spdif;
    unsigned char SummerTime;
    unsigned char TimeNotation;
} sceScfT10kConfig;

/* A reading of the drive's clock, which runs on Japanese time. Every number is binary coded decimal. */
typedef struct {
    unsigned char stat;
    unsigned char second;
    unsigned char minute;
    unsigned char hour;
    unsigned char pad;
    unsigned char day;
    unsigned char month;
    unsigned char year;
} sceCdCLOCK;

int sceScfGetLanguage(void);
void sceScfSetT10kConfig(const sceScfT10kConfig *config);
int sceScfGetAspect(void);
int sceScfGetSpdif(void);
int sceScfGetTimeZone(void);
int sceScfGetDateNotation(void);
int sceScfGetSummerTime(void);
int sceScfGetTimeNotation(void);
void sceScfGetGMTfromRTC(sceCdCLOCK *clock);
void sceScfGetLocalTimefromRTC(sceCdCLOCK *clock);

#ifdef __cplusplus
}
#endif

#endif
