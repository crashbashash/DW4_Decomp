-- matg05.lua
-- Runs when a player enters or leaves its area. With somebody in it, starts enemy group 6, unless flag 105 (set by
-- gene06.lua when group 6 is finished) is on. Once it is on, the area is switched off for the rest of this stay, as
-- there is nothing left to start. With nobody there it does nothing, so a group that has begun is not halted here.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(105) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-06")
    else
        be:MATsetRun(0)
    end
end
