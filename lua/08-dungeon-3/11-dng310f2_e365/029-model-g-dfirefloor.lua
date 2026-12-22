-- matt01.lua
-- Switches the fire floor by area: it is set to its ON state while a player stands in the area and to OFF when nobody
-- is left there.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dfirefloor", 0, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dfirefloor", 0, "SETLABEL", "SQ_WAIT/OFF")
end
