-- gene110.lua
-- Runs when enemy group 110 is finished and starts the next group: 174 while flag 64 is off, 173 while it is on. In
-- this stage flag 64 means that the ambush with Tonogekomon is still to come; mate00.lua clears it when the ambush
-- begins. Which enemies the groups hold is in the stage's generator files.
if be:FLGisOn(64) == 0 then
    be:sd("GENERATER", nil, -1, "START", "GENE-174")
elseif be:FLGisOn(64) == 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-173")
end
