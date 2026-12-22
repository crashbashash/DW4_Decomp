-- matt06.lua
-- The first time a player enters the area, plays the sequence SQ_DDMG on the g_dcap objects 1 to 20 and sets flag
-- 187, which keeps them from being placed again when the stage is next loaded.
local local_0
if be:MATisPlayer() == 1 and be:FLGisOn(187) ~= 1 then
    for ramNo = 1, 20 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
    be:FLGset(187, 1)
end
