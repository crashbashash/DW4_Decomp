-- matt06.lua
-- Switches laser guns 4 and 5 on while a player is in the area this script belongs to, and off again when nobody is
-- left in it.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_dlasergun", 4, "SETLABEL", "SQ_WAIT/ON")
    be:sd("MODELCTRL", "g_dlasergun", 5, "SETLABEL", "SQ_WAIT/ON")
else
    be:sd("MODELCTRL", "g_dlasergun", 4, "SETLABEL", "SQ_WAIT/OFF")
    be:sd("MODELCTRL", "g_dlasergun", 5, "SETLABEL", "SQ_WAIT/OFF")
end
