-- matg08.lua
-- When a player is in the area, takes away the enemies of group 12 and starts group 8, unless flag 218 (set when
-- group 8 is finished) is on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    if be:FLGisOn(218) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08", 1)
    end
end
