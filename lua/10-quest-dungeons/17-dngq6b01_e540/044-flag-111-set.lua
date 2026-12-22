-- matg07.lua
-- Starts enemy group 7 and sets flag 111 (group 7 has been started) while a player is in the area; when nobody is
-- left in it, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-07")
    be:FLGset(111, 1)
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07")
end
