-- matg02.lua
-- Starts enemy group 2, or its variant 2V on difficulty 2, when a player enters the area, unless flag 101 is set.
-- When nobody is in the area any more, no more of its enemies come.
local local_0 = "GENE-02"
if be:SYSgetDifficulty() == 2 then
    local_0 = "GENE-02V"
end
if be:MATisPlayer() == 1 then
    if be:FLGisOn(101) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", local_0)
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", local_0)
end
