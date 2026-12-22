-- matc01.lua
-- Pad for the Gate Disk in this stage: when a player enters or leaves its area, calls the shared gate helper, but
-- only while the script variable g_security is 1.
if g_security == 1 then
    funcSecurityGate("dng307b2", 1, 0)
end
