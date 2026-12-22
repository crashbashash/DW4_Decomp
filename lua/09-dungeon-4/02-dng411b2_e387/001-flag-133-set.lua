-- ded_g_d4bkwall.lua
-- When the breakable wall of dungeon 4 dies, sets flag 133, so that the wall and g_dcap objects 0 and 1 are not put
-- there again on the next visit, and plays the damage sequence on those two objects.
local local_0
be:FLGset(133, 1)
for ramNo = 0, 1 do
    be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
end
