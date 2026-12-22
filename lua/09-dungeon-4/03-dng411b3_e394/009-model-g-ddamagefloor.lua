-- matt03.lua
-- Switches damage floor 5 on while at least one player is in the area, and off again when nobody is left in it.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_ddamagefloor", 5, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_ddamagefloor", 5, "SETLABEL", "SQ_WAIT/OFF")
end
