-- matt07.lua
-- Second area for damage floors 44 to 54: they are on while a player is in this area or in the first one (matt06),
-- and go off when both are empty. Each area remembers in a global whether somebody is in it.
local local_0
if be:MATisPlayer() == 1 then
    g_matt07 = 1
else
    g_matt07 = 0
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
