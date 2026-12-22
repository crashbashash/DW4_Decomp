-- matt01.lua
-- Switches fire floor 0 on while at least one player is in its area, and off again when nobody is left there.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dfirefloor", 0, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dfirefloor", 0, "SETLABEL", "SQ_WAIT/OFF")
end
