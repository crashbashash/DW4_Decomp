-- matc01.lua
-- Runs when a player enters or leaves the area of the security gate, the pad for the Gate Disk. Operates the gate for
-- this stage, but only once it has been powered on, which happens when enemy group 9 is finished.
if g_security == 1 then
    funcSecurityGate("dng309b3", 2, 0)
end
