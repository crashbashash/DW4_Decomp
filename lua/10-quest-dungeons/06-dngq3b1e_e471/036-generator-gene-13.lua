-- matg13.lua
-- On any difficulty above the lowest, takes away enemy groups 6 and 8 and starts group 13 when a player is in the
-- area. Needs flag 121 on and flag 112 (group 13 finished) off.
if be:SYSgetDifficulty() > 0 and be:MATisPlayer() == 1 and be:FLGisOn(121) == 1 and be:FLGisOn(112) ~= 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
end
