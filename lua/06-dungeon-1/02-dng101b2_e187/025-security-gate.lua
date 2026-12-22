-- matc01.lua
-- Works the security gate, the pad for the Gate Disk, when a player enters or leaves its area. It does so only once
-- the gate has been switched on, which happens when enemy group 2 is finished.
if g_security == 1 then
    funcSecurityGate("dng101b2", 1, 0)
end
