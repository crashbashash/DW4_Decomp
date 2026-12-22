-- matc01.lua
-- Runs the security gate, the pad for the Gate Disk, when a player enters or leaves its area. It works only once the
-- gate has power, which it gets when enemy group 3 is finished.
if g_security == 1 then
    funcSecurityGate("dng102b2", 2, 0)
end
