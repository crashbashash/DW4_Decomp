-- matt13.lua
-- When a player is in this area, sets flag 160 and the stage's variable g_r02mode to 3. At the stage's start, g_dcap
-- objects from number 0 on are placed only while flag 160 is off.
if be:MATisPlayer() == 1 then
    be:FLGset(160, 1)
    g_r02mode = 3
end
