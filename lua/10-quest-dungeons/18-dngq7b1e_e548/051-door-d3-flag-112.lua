-- gene13.lua
-- When enemy group 13 is finished, sets flag 112 so that the group does not come again. If flag 111 (group 12
-- finished) is on too, opens door 7 and makes its invisible wall passable.
be:FLGset(112, 1)
if be:FLGisOn(111) == 1 then
    be:sd("MODELCTRL", "g_d3door", 7, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 45)
end
