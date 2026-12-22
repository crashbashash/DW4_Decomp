-- matt01.lua
-- Switches damage floors 1 to 4 on while a player is in the area, and off again when nobody is left in it.
local local_0
if be:MATisPlayer() == 1 then
    for i = 1, 4 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON")
    end
else
    for i = 1, 4 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
    end
end
