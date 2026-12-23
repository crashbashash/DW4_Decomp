-- matx02.lua
-- Runs when a player enters or leaves the area of a Gate Disk pad in the forest grove (stag0302) and hands over to
-- funcSecurityGate, the function library's helper for these pads. The Gate Disk takes the party back to the Main
-- Lobby, stage stagML11 (gatedisc.lua). The other pad, matx03.lua, passes 2 and 1 instead of 1 and 0; what the two
-- numbers stand for is not known.
funcSecurityGate("stag0302", 1, 0)
