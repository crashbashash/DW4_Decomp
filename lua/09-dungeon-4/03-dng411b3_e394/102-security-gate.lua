-- matc01.lua
-- Runs when a player enters or leaves the Gate Disk pad of this dungeon stage; once the pad is switched on
-- (g_security is 1), it calls the helper that operates the pad.
if g_security == 1 then
    funcSecurityGate("dng411b3", 1, 0)
end
