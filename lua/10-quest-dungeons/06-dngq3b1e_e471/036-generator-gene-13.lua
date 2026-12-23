-- matg13.lua
-- On hard and very hard only, starts enemy group 13 when a player is in the area and takes away groups 6 and 8, whose
-- own areas take away group 13 in turn. Needs flag 121 on (set outside this stage; the exit then ends the visit with
-- the closing scene) and flag 112 (group 13 finished) off.
if be:SYSgetDifficulty() > 0 and be:MATisPlayer() == 1 and be:FLGisOn(121) == 1 and be:FLGisOn(112) ~= 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
end
