-- matg05.lua
-- Starts enemy group 5 while a player is in the area and lets no more of it come when nobody is. Sets flag 109 (group
-- 5 was started), by which another script of the stage later takes the group away.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-05")
    be:FLGset(109, 1)
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05")
end
