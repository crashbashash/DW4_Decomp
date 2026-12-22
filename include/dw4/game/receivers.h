#ifndef DW4_GAME_RECEIVERS_H
#define DW4_GAME_RECEIVERS_H

/* The ram numbers a message can be sent to besides one ram's own: every ram of the group or info, or the first of them that does not
 * run. A receiver registered under ANY_RAM takes the messages to every number. */
enum { ANY_RAM = -1, IDLE_RAM = -2 };

#endif
