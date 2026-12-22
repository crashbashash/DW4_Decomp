-- matt04.lua
-- The first time a player steps on this area, the g_dcap objects 2 to 5 play their SQ_DDMG sequence. Flag 189 is set
-- so that it happens only once; while it is off, the stage's start script puts these objects in place.
local local_0
if be:MATisPlayer() == 1 and be:FLGisOn(189) ~= 1 then
    for ramNo = 2, 5 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
    be:FLGset(189, 1)
end
