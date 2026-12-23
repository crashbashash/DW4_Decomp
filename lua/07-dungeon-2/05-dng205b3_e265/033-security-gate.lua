-- matc01.lua
-- When a player enters or leaves the pad for the Gate Disk, calls the stage's security gate helper for this dungeon,
-- but only while the script global g_security is 1. The pad is powered up by gene01.lua when enemy group 1 is
-- finished; g_security is set by gene01.lua and start.lua.
if g_security == 1 then
    -- This stage's name and entrance 1 are remembered for the return gate; 0 is the copy of the pad g_security. The
    -- helper is in the stage's func.lua.
    funcSecurityGate("dng205b3", 1, 0)
end
