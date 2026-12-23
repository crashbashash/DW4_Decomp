-- matg16.lua
-- When a player is in the area of enemy group 16, starts that group, unless flag 149 (set once group 16 is finished)
-- is on; then the area is switched off for the rest of the visit. Leaving the area does not stop the group, but the
-- areas of groups 9, 11, 15 and 20 take it away. Why it withdraws no other group itself is not known.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(149) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-16")
    else
        -- The group is beaten, so the area is dead from now on: its script does not run again during this stay.
        be:MATsetRun(0)
    end
end
