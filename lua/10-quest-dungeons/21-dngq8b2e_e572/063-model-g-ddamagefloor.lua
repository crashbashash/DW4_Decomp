-- matt05.lua
-- Switches damage floors 33 to 43 on while a player is in the area, and off again when nobody is left in it.
local local_0
if be:MATisPlayer() == 1 then
    for i = 33, 43 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON")
    end
else
    for i = 33, 43 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
    end
end
