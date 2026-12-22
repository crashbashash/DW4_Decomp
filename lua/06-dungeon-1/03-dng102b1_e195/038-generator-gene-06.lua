-- matg05.lua
-- Starts enemy group 6 when a player is in the area, as long as flag 105 (set when group 6 is finished) is off. Once
-- the flag is on, it calls MATsetRun(0) for the area instead.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(105) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06")
    else
        be:MATsetRun(0)
    end
end
