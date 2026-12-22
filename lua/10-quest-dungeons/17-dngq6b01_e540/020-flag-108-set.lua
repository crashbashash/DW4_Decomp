-- matg04.lua
-- Starts enemy group 4 while a player is in the area and lets no more of it come when nobody is. Sets flag 108 (group
-- 4 was started), by which another script of the stage later takes the group away.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-04")
    be:FLGset(108, 1)
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04")
end
