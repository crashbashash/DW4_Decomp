-- matt06.lua
-- Switches laser gun 1 on while a player is in its area and off when the area is left.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dlasergun", 1, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dlasergun", 1, "SETLABEL", "SQ_WAIT/OFF")
end
