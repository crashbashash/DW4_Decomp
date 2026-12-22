-- matt01.lua
-- The first time a player enters or leaves the area, plays the damage sequence on the five g_dcap objects. Sets flag
-- 188, so that this happens only once and the objects are not placed again when the stage starts.
local local_0
if be:FLGisOn(188) ~= 1 then
    be:FLGset(188, 1)
    for ramNo = 0, 4 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
