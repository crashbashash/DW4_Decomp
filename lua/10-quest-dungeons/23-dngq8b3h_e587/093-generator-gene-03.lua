-- matg03.lua
-- When a player is in the area, takes enemy group 7 away, including its living enemies, and starts group 3 unless
-- flag 189 (set when group 3 is finished) is on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    if be:FLGisOn(189) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03", 1)
    end
end
