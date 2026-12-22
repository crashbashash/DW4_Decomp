-- matc01.lua
-- Runs when a player enters or leaves the security gate's area: once the gate is switched on in this stage, it
-- handles the pad where the Gate Disk can be used.
if g_security == 1 then
    funcSecurityGate("dng308b3", 1, 0)
end
