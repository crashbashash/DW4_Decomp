-- matc01.lua
-- Runs when a player enters or leaves the security gate's area: once the stage's start script has switched the gate
-- on, calls the helper for the pad where the Gate Disk is used, for this stage and entrance 2.
if g_security == 1 then
    funcSecurityGate("dng411b2", 2, 0)
end
