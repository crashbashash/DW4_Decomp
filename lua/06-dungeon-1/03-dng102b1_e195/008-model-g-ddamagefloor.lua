-- matt01.lua
-- Switches damage floors 0 and 1 on while a player is in their area, and off when nobody is there any more.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_ddamagefloor", 0, "SETLABEL", "SQ_WAIT/ON")
    be:sd("MODELCTRL", "g_ddamagefloor", 1, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_ddamagefloor", 0, "SETLABEL", "SQ_WAIT/OFF")
    be:sd("MODELCTRL", "g_ddamagefloor", 1, "SETLABEL", "SQ_WAIT/OFF")
end
