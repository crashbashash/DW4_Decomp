-- matt03.lua
-- Second area for damage floors 11 to 21: they are on while a player is in this area or in the first one (matt02),
-- and go off when both are empty. Each area remembers in a global whether somebody is in it.
local local_0
if be:MATisPlayer() == 1 then
    g_matt03 = 1
else
    g_matt03 = 0
end
if g_matt02 == 1 or g_matt03 == 1 then
    for i = 11, 21 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON")
    end
else
    for i = 11, 21 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
    end
end
