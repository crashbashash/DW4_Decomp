-- gene12.lua
-- When enemy group 12 is finished, opens door 4, removes its invisible wall and sets flag 111, so that the group
-- stays away and the door open. Also plays SQ_DDMG on the 15 g_dcap objects; the test of flag 126 before it is always
-- true, as 0 is true in Lua 4.
local local_0
be:sd("MODELCTRL", "g_d3door", 4, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT", 45)
be:FLGset(111, 1)
if be:FLGisOn(126) then
    for i = 0, 14 do
        be:sd("MODELCTRL", "g_dcap", i, "SQ_DDMG", 30)
    end
end
