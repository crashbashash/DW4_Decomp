-- matg08.lua
-- Starts enemy group 8 and sets flag 112 (group 8 has been started) while a player is in the area; when nobody is
-- left in it, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-08")
    be:FLGset(112, 1)
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-08")
end
