-- matc01.lua
-- When a player enters or leaves the pad for the Gate Disk, calls the stage's security gate helper for this dungeon,
-- but only while the script global g_security is 1.
if g_security == 1 then
    funcSecurityGate("dng205b3", 1, 0)
end
