#ifndef DW4_SUPPORT_VERSION_H
#define DW4_SUPPORT_VERSION_H

/* The releases for the PlayStation 2, in the order they were made. A build names its own with
 * -DVERSION=VERSION_EUR; without it the source is the USA release. */
#define VERSION_JPN 0 /* SLPS-25453, December 2004 */
#define VERSION_USA 1 /* SLUS-20836, February 2005 */
#define VERSION_EUR 2 /* SLES-53405, July 2005 */

#ifndef VERSION
#define VERSION VERSION_USA
#endif

#endif
