-- matc01.lua
-- Runs when a player enters or leaves the pad for the Gate Disk: calls the pad's helper for this stage, but only once
-- the pad has been switched on by finishing enemy group 3.
if g_security == 1 then
    funcSecurityGate("dng103f2", 3, 0)
end
