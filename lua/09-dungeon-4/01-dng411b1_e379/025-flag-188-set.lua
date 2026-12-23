-- matt01.lua
-- Runs when a player enters or leaves the area. The first time, it makes the five g_dcap objects, flat lids over
-- squares of the floor plan, break up and vanish. Flag 188 (lids gone) makes this happen only once and keeps the
-- start script from placing them again. Such lids usually hide a room until it is found; what these five cover is not
-- known.
local local_0
if be:FLGisOn(188) ~= 1 then
    be:FLGset(188, 1)
    for ramNo = 0, 4 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
