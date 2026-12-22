-- matg10.lua
-- Starts enemy group 11 and sets flag 115 (group 11 has been started) while a player is in the area; when nobody is
-- left in it, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-11")
    be:FLGset(115, 1)
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-11")
end
