-- matt03.lua
-- Switches the three damage floors 0 to 2 on while a player is in their area, and off again when nobody is left
-- there. Runs when a player enters or leaves the area.
local local_0
if be:MATisPlayer() == 1 then
    for i = 0, 2 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON")
    end
else
    for i = 0, 2 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
    end
end
