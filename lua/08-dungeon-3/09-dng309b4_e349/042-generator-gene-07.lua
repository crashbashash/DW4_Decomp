-- matg07.lua
-- When a player is in the area, takes away the enemies of group 11 and starts group 7, unless flag 217 (set when
-- group 7 is finished) is on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    if be:FLGisOn(217) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
end
