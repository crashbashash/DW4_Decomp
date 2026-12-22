-- gene08.lua
-- When enemy group 8 is finished, opens doors 3 and 4, plays SQ_DDMG on the g_dcap objects 38 to 41 and sets flag
-- 141, so that the fight does not start again and door 4 is open when the stage is next loaded.
local local_0
be:sd("MODELCTRL", "g_d4door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(141, 1)
for i = 38, 41 do
    be:sd("MODELCTRL", "g_dcap", i, "SQ_DDMG", 30)
end
