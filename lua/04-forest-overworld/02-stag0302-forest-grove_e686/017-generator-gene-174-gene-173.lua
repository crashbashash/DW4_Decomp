-- gene110.lua
-- When enemy group 110 is finished, starts the next group: 174 while flag 64 (shop counter interaction) is off, 173
-- once it is on.
if be:FLGisOn(64) == 0 then
    be:sd("GENERATER", nil, -1, "START", "GENE-174")
elseif be:FLGisOn(64) == 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-173")
end
