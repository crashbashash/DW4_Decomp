-- matt02.lua
-- Switches damage floors 2 to 5 on while a player is in the area and off again when nobody is left in it.
local local_0
if be:MATisPlayer() == 1 then
    for i = 2, 5 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON")
    end
else
    for i = 2, 5 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
    end
end
