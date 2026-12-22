-- matt14.lua
-- When a player is in this area, sets flag 161. At the stage's start, g_dcap objects from number 18 on are placed
-- only while flags 161 and 152 are both off.
if be:MATisPlayer() == 1 then
    be:FLGset(161, 1)
end
