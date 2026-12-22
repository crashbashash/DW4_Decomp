-- matc01.lua
-- When a player enters or leaves the security gate's pad, runs the Gate Disk handling for this stage, but only once
-- the script global g_security is 1.
if g_security == 1 then
    funcSecurityGate("dng412b2", 2, 0)
end
