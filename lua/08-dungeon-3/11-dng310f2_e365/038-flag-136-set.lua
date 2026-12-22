-- gene06.lua
-- Runs when enemy group 6 is finished: opens door 5 and the invisible wall in it, and sets flag 136, so that the door
-- stays open and the group does not come again.
be:sd("MODELCTRL", "g_dtdoor", 5, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT", 45)
be:FLGset(136, 1)
