-- matt02.lua
-- Switches damage floors 2 to 9 on while a player is in their area, and off when nobody is there any more.
local local_0
if be:MATisPlayer() == 1 then
    for i = 2, 9 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON")
    end
else
    for i = 2, 9 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
    end
end
