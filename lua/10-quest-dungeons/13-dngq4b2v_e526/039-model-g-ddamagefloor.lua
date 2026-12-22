-- matt06.lua
-- Runs when a player enters or leaves an area: switches damage floors 4 and 5 on while somebody is in the area and
-- off when nobody is.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_ddamagefloor", 4, "SETLABEL", "SQ_WAIT/ON")
    be:sd("MODELCTRL", "g_ddamagefloor", 5, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_ddamagefloor", 4, "SETLABEL", "SQ_WAIT/OFF")
    be:sd("MODELCTRL", "g_ddamagefloor", 5, "SETLABEL", "SQ_WAIT/OFF")
end
