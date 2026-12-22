-- mata04.lua
-- Starts enemy group 71 the first time all players stand in the area together; a variable keeps it from starting
-- again during the same visit.
if be:MATisAllPlayer() == 1 and g_IFLG04 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-71")
    g_IFLG04 = 1
end
