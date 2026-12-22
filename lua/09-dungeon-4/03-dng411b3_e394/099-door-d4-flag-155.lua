-- gene22.lua
-- When enemy group 22 is finished, opens doors 15 and 16, removes their invisible walls and plays a sequence on
-- g_dcap objects 42 to 49. Sets flag 155, which keeps door 16 open when the stage is loaded again.
local local_0
be:sd("MODELCTRL", "g_d4door", 15, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d4door", 16, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall17", 0, "OFFHIT", 45)
be:FLGset(155, 1)
for i = 42, 49 do
    be:sd("MODELCTRL", "g_dcap", i, "SQ_DDMG", 30)
end
