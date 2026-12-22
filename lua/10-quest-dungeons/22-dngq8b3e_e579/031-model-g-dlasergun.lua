-- matt07.lua
-- Switches laser gun 5 of the stage on while a player stands in its area, and off again when nobody is left there.
-- Runs when a player enters or leaves the area.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dlasergun", 5, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dlasergun", 5, "SETLABEL", "SQ_WAIT/OFF")
end
