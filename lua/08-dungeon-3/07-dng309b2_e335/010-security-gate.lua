-- matc01.lua
-- When a player enters or leaves the security gate's area, runs the pad for the Gate Disk for this stage, but only if
-- the gate has been switched on, which happens once enemy group 7 is finished.
if g_security == 1 then
    funcSecurityGate("dng309b2", 2, 0)
end
