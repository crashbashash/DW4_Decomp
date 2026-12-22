-- matc01.lua
-- When a player enters or leaves the security gate's pad, runs the helper for using the Gate Disk there, with this
-- stage as the gate's place. Works only once the gate is powered, which happens when enemy group 2 is finished.
if g_security == 1 then
    funcSecurityGate("dng308b2", 2, 0)
end
