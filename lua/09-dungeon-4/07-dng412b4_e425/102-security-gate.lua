-- matc01.lua
-- Runs the pad for the Gate Disk when a player enters or leaves its area, but only once the pad has power (g_security
-- is 1), which it gets when enemy group 2 is finished.
if g_security == 1 then
    funcSecurityGate("dng412b4", 5, 0)
end
