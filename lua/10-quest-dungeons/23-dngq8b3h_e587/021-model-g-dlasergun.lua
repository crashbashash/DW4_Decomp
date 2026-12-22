-- matt01.lua
-- Switches laser gun 0 on while at least one player is in its area, and off again when nobody is left in it.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dlasergun", 0, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dlasergun", 0, "SETLABEL", "SQ_WAIT/OFF")
end
