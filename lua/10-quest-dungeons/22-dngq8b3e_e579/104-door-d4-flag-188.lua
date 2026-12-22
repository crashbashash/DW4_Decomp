-- gene02.lua
-- When enemy group 2 is finished, opens door 0 and sets flag 188, which keeps the group from coming again and the
-- door open when the stage is entered later.
be:FLGset(188, 1)
be:sd("MODELCTRL", "g_d4door", 0, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
