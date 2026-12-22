-- gene07.lua
-- When enemy group 7 is finished, sets flag 172, which keeps the group from being started again. If group 6 is
-- finished too (flag 171), opens door 4 and takes away its invisible wall.
be:FLGset(172, 1)
if be:FLGisOn(171) == 1 then
    be:sd("MODELCTRL", "g_d3door", 4, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
end
