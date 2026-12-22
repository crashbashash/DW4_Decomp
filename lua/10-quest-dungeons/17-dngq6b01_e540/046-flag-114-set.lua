-- matg09.lua
-- Starts enemy group 10 and sets flag 114 (group 10 has been started) while a player is in the area; when nobody is
-- left in it, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-10")
    be:FLGset(114, 1)
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-10")
end
