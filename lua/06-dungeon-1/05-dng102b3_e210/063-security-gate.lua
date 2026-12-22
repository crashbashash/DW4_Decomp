-- matc01.lua
-- Runs when a player enters or leaves the area of the Gate Disk pad and operates the pad for this stage, but only
-- once it has been powered up, which happens when enemy group 2 is finished.
if g_security == 1 then
    funcSecurityGate("dng102b3", 1, 0)
end
