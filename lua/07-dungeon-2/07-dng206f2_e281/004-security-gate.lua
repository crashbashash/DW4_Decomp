-- matc01.lua
-- Runs when a player enters or leaves the area of the Gate Disk pad: it operates the pad for this stage, but only
-- once the pad has been switched on, which happens when enemy group 1 is finished.
if g_security == 1 then
    funcSecurityGate("dng206f2", 7, 0)
end
