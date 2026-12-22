-- matt20.lua
-- When a player is in the area, sets flag 209 and puts the first Trailmon line's variable g_r01mode to 3. While the
-- flag is off, the stage's start script places g_dcap objects from number 18 on.
if be:MATisPlayer() == 1 then
    be:FLGset(209, 1)
    g_r01mode = 3
end
