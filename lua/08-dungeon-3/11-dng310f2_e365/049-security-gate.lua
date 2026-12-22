-- matc01.lua
-- Runs the security gate, the pad for the Gate Disk, when a player enters or leaves its area. It works only once the
-- gate has power, which it has on arrival if enemy group 3 was finished earlier (flag 133).
if g_security == 1 then
    funcSecurityGate("dng310f2", 12, 0)
end
