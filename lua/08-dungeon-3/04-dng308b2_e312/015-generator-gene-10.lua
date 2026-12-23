-- matg10.lua
-- When a player enters the area, starts enemy group 10, unless flag 125 shows that the group was already finished;
-- gene10.lua sets it. In that case the area is switched off for the rest of this stay. The script does not halt the
-- group when the players leave: it is taken away by the areas of groups 6, 8 and 11.
if be:MATisPlayer() == 1 then
    -- Flag 125: enemy group 10 is finished. Why this area, unlike most others here, does not halt its group when
    -- everybody has left is not known.
    if be:FLGisOn(125) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-10")
    else
        -- The area is dead from now on: its script does not run again until the stage is entered anew.
        be:MATsetRun(0)
    end
end
