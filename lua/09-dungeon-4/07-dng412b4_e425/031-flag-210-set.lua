-- matt21.lua
-- When a player is in the area, sets flag 210 and puts the second Trailmon line's variable g_r02mode to 3. While the
-- flag is off, the stage's start script places g_dcap objects from number 0 on.
if be:MATisPlayer() == 1 then
    be:FLGset(210, 1)
    g_r02mode = 3
end
