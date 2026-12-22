-- matt01.lua
-- Switches the two damage floors of the stage on while a player is in the area, and off when a player leaves and
-- nobody is in it any more.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_ddamagefloor", 0, "SETLABEL", "SQ_WAIT/ON")
    be:sd("MODELCTRL", "g_ddamagefloor", 1, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_ddamagefloor", 0, "SETLABEL", "SQ_WAIT/OFF")
    be:sd("MODELCTRL", "g_ddamagefloor", 1, "SETLABEL", "SQ_WAIT/OFF")
end
