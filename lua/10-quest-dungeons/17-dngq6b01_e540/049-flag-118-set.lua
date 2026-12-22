-- matg12.lua
-- Starts enemy group 14 and sets flag 118 (group 14 has been started) while a player is in the area; when nobody is
-- left in it, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-14")
    be:FLGset(118, 1)
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-14")
end
