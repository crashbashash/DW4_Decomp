-- matg16.lua
-- When a player is in the area of enemy group 16, starts that group unless flag 149 (set once group 16 is finished)
-- is on; if it is on, calls MATsetRun(0) for the area instead. Leaving the area does not stop the group.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(149) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-16")
    else
        be:MATsetRun(0)
    end
end
