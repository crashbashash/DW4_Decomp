-- matt03.lua
-- Switches damage floor 14 on while a player is in the area and off when the area is left.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_ddamagefloor", 14, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_ddamagefloor", 14, "SETLABEL", "SQ_WAIT/OFF")
end
