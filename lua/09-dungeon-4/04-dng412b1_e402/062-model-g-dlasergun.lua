-- matt02.lua
-- Turns laser gun 0 on while a player is in the area and off when nobody is in it any more.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dlasergun", 0, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dlasergun", 0, "SETLABEL", "SQ_WAIT/OFF")
end
