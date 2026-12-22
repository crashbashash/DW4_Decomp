-- matt05.lua
-- Switches laser gun 4 on while at least one player is in its area, and off again when nobody is left in it.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dlasergun", 4, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dlasergun", 4, "SETLABEL", "SQ_WAIT/OFF")
end
