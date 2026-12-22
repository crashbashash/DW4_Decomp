-- matt03.lua
-- Turns laser gun 1 on while a player is in the area and off when nobody is in it any more.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dlasergun", 1, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dlasergun", 1, "SETLABEL", "SQ_WAIT/OFF")
end
