-- matg01.lua
-- When a player enters the area, lets all enemies act and starts enemy group 1, unless flag 112 (set when that group
-- is finished) is on. When nobody is left in the area, no more of the group come.
if be:MATisPlayer() == 1 then
    be:sd("ENEMY", nil, -1, "ONCTRL")
    if be:FLGisOn(112) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01")
end
