-- matg01.lua
-- Starts enemy group 1 when a player is in its area and sets flag 105, by which the move to another block knows to
-- reset that group; when nobody is left in the area, no more of its enemies come.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-01")
    be:FLGset(105, 1)
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
end
