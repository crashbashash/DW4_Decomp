-- matt07.lua
-- Runs when a player enters or leaves an area: switches laser gun 5 on while somebody is in the area and off when
-- nobody is.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dlasergun", 5, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dlasergun", 5, "SETLABEL", "SQ_WAIT/OFF")
end
