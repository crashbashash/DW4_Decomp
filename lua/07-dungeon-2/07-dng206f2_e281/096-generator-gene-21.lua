-- matg21.lua
-- When a player enters or leaves this area while somebody is in it, starts enemy group 21 as long as flag 152 (set
-- when group 21 is finished) is off; once it is on, calls MATsetRun(0) instead. No other group is taken away.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(152) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-21")
    else
        be:MATsetRun(0)
    end
end
