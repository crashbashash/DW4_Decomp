-- matg06.lua
-- Starts enemy group 6 while a player is in the area and lets no more of it come when nobody is. Sets flag 110 (group
-- 6 was started), by which another script of the stage later takes the group away.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-06")
    be:FLGset(110, 1)
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-06")
end
