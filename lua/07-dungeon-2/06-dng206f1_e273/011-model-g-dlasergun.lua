-- matt08.lua
-- Switches laser gun 7 on while a player is in its area, and off again when nobody is left in it.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dlasergun", 7, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dlasergun", 7, "SETLABEL", "SQ_WAIT/OFF")
end
