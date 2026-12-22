-- matg10.lua
-- When a player is in the area, starts enemy group 13, but only on difficulty 2 and while flag 112 is off; that flag
-- is set when the group is finished, so that it does not come again.
if be:MATisPlayer() == 1 then
    if be:SYSgetDifficulty() == 2 and be:FLGisOn(112) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-13")
    end
    be:MATsetRun(0)
end
