-- matt03.lua
-- Switches damage floors 0 to 2 on while at least one player is in the area, and off again when nobody is left in it.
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
