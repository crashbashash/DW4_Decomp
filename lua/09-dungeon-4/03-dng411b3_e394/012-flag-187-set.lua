-- matt06.lua
-- The first time a player enters the area, plays SQ_DDMG on the g_dcap objects 1 to 20, flat lids that cover squares
-- of the floor plan, so that they break up and vanish and show what they hid. Sets flag 187, which keeps start.lua
-- from placing them again when the stage is next loaded.
local local_0
if be:MATisPlayer() == 1 and be:FLGisOn(187) ~= 1 then
    for ramNo = 1, 20 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
    be:FLGset(187, 1)
end
