-- matt03.lua
-- Switches laser gun 2 on while a player is in its area and off when nobody is left there.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dlasergun", 2, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dlasergun", 2, "SETLABEL", "SQ_WAIT/OFF")
end
