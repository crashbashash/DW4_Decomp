-- matc01.lua
-- Runs when a player enters or leaves the area of the security gate, the pad where the Gate Disk is used, and
-- operates it through funcSecurityGate (func.lua) for this stage, dng309b4. It does so only while g_security is 1.
-- The pad is powered up when enemy group 1 is beaten (gene01.lua); g_security is set by gene01.lua and start.lua.
if g_security == 1 then
    -- The stage's name is dng309b4. What the values 1 and 0 stand for is not known here; the helper is in func.lua.
    funcSecurityGate("dng309b4", 1, 0)
end
