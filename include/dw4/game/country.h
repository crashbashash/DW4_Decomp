#ifndef DW4_COUNTRY_H
#define DW4_COUNTRY_H

#include "dw4/support/version.h"

namespace Gap {
namespace Bec {

/* The country the game speaks to. It chooses the texts, the loading screens and the start values of the options;
 * the Lua scripts take their text files by it: JPN_, USA_, ENG_, FRA_, ITA_, GER_, SPN_. */
enum COUNTRY {
    COUNTRY_JAPAN = 0,
    COUNTRY_USA = 1,
    COUNTRY_ENGLAND = 2,
    COUNTRY_FRANCE = 3,
    COUNTRY_ITALY = 4,
    COUNTRY_GERMANY = 5,
    COUNTRY_SPAIN = 6
};

/* The part of the world a release is sold in; the scripts choose the opening movie by it. */
enum AREA { AREA_JAPAN = 0, AREA_USA = 1, AREA_EUROPE = 2 };

#if VERSION == VERSION_JPN
static const AREA g_area = AREA_JAPAN;
static const int g_country = COUNTRY_JAPAN;
#elif VERSION == VERSION_USA
static const AREA g_area = AREA_USA;
static const int g_country = COUNTRY_USA;
#else
/* The European game takes the country from the console's language at start-up, and the title menu's options change it. */
static const AREA g_area = AREA_EUROPE;
extern int g_country;
#endif

}
}

#endif
