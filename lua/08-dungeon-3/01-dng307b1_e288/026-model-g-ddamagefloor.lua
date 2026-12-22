-- matt01.lua
-- Runs when a player enters or leaves the area of the damage floor: switches the floor on while somebody is in the
-- area and off when nobody is.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_ddamagefloor", 0, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_ddamagefloor", 0, "SETLABEL", "SQ_WAIT/OFF")
end
