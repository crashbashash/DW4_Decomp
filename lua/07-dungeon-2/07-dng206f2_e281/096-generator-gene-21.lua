-- matg21.lua
-- Runs when a player enters or leaves the area. While somebody is in it, starts enemy group 21, unless flag 152 (set
-- when group 21 is finished) shows that it was already beaten; then the area is switched off for the rest of the
-- stay. Unlike most such areas of this stage, it takes no other enemy group away; why is not known.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(152) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-21")
    else
        be:MATsetRun(0)
    end
end
