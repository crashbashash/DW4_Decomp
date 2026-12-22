-- matt04.lua
-- Switches fire floor 3 to its ON state while a player is in its area, and to OFF when the last one has left.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dfirefloor", 3, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dfirefloor", 3, "SETLABEL", "SQ_WAIT/OFF")
end
