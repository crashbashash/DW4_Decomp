-- matc01.lua
-- Runs when a player enters or leaves the Gate Disk pad's area: operates the pad through the security gate helper,
-- but only while the script global g_security is 1.
if g_security == 1 then
    funcSecurityGate("dng309b4", 1, 0)
end
