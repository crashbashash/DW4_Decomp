-- matg21.lua
-- When a player enters the area, takes away enemy groups 15 and 19 and starts group 21, unless flag 154 (set when
-- group 21 is finished) is on. When nobody is in the area any more, group 21 makes no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
    if be:FLGisOn(154) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-21", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-21", 1)
end
