-- matc01.lua
-- Pad for the Gate Disk: when a player enters or leaves it and the security gate is active (g_security is 1), calls
-- the gate helper for this stage, dng412b3, with entrance 2.
if g_security == 1 then
    funcSecurityGate("dng412b3", 2, 0)
end
