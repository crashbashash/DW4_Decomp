-- matt06.lua
-- Switches damage floors 44 to 54 on while a player is in this area or in the second one that shares them (matt07),
-- and off when both are empty. Each area remembers in a global whether somebody is in it.
local local_0
if be:MATisPlayer() == 1 then
    g_matt06 = 1
else
    g_matt06 = 0
end
if g_matt06 == 1 or g_matt07 == 1 then
    for i = 44, 54 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON")
    end
else
    for i = 44, 54 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
    end
end
