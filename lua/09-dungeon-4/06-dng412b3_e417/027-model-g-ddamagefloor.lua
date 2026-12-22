-- matt02.lua
-- Switches damage floors 4 to 9 on while a player is in this area and off again when nobody is left in it.
local local_0
if be:MATisPlayer() == 1 then
    for i = 4, 9 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON")
    end
else
    for i = 4, 9 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
    end
end
