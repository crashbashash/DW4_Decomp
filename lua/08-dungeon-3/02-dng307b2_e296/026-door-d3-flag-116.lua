-- gene03.lua
-- When enemy group 3 is finished, opens door 1 and its invisible wall and sets flag 116, so that the group does not
-- come again and the door stays open. It also takes away g_dcap object 0, the flat lid that hides the room behind
-- breakable wall 0, unless that wall was broken before (flag 136) and the lid went with it.
be:sd("MODELCTRL", "g_d3door", 1, "SQ_SWON", 30)
be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
be:FLGset(116, 1)
-- Flag 136: breakable wall 0 is destroyed. Its script ded_g_d3bkwall.lua sets it and has then already removed the
-- lid.
if be:FLGisOn(136) == 0 then
    -- SQ_DDMG makes the lid vanish, so the room can be seen.
    be:sd("MODELCTRL", "g_dcap", 0, "SQ_DDMG", 30)
end
