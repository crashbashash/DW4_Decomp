-- matg02.lua
-- Runs when a player enters or leaves an area: while somebody is in it, enemy group 2 is started, unless flag 101 is
-- on. That flag is set when the group is finished, so it does not come again.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(101) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-02")
    else
        be:MATsetRun(0)
    end
end
