-- matt06.lua
-- Switches laser gun 3 on while at least one player is in its area, and off again when nobody is left in it.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dlasergun", 3, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dlasergun", 3, "SETLABEL", "SQ_WAIT/OFF")
end
