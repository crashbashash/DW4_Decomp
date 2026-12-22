-- matc01.lua
-- Runs when a player enters or leaves the area of the Gate Disk pad and works the pad, but only once it has power,
-- which it gets when enemy group 3 is finished.
if g_security == 1 then
    funcSecurityGate("dng205b2", 2, 0)
end
