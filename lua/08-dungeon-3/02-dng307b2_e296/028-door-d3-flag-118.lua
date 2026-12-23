-- gene05.lua
-- When enemy group 5 is finished, opens doors 2 and 3 with their invisible walls and sets flag 118, so that the group
-- does not come again and the doors stay open. It also takes away g_dcap object 1, the flat lid that hides the room
-- behind breakable wall 1, unless that wall was broken before (flag 137) and the lid went with it.
be:sd("MODELCTRL", "g_d3door", 2, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT", 45)
be:sd("MODELCTRL", "g_d3door", 3, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT", 45)
be:FLGset(118, 1)
-- Flag 137: breakable wall 1 is destroyed. Its script ded_g_d3bkwall.lua sets it and has then already removed the
-- lid.
if be:FLGisOn(137) == 0 then
    -- SQ_DDMG makes the lid vanish, so the room can be seen.
    be:sd("MODELCTRL", "g_dcap", 1, "SQ_DDMG", 30)
end
