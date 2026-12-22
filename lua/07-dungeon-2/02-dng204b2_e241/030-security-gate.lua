-- matc02.lua
-- Runs the pad for the Gate Disk in this dungeon block when a player enters or leaves its area, provided the pad has
-- been switched on (g_security is 1, set at the start of the stage).
if g_security == 1 then
    funcSecurityGate("dng204b2", 1, 0)
end
