-- matg09.lua
-- Starts enemy group 9 when a player is in its area, but only in the later part of the quest, while flag 121 is on:
-- it is set outside this stage, and with it on the exit ends the visit with the closing scene. Flag 108, set when the
-- group is finished, keeps it from coming again.
if be:FLGisOn(121) == 1 and be:MATisPlayer() == 1 and be:FLGisOn(108) ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-09")
end
