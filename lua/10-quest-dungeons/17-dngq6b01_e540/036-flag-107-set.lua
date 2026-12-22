-- matg03.lua
-- Starts enemy group 3 and sets flag 107 (group 3 has been started) while a player is in the area; when nobody is
-- left in it, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-03")
    be:FLGset(107, 1)
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-03")
end
