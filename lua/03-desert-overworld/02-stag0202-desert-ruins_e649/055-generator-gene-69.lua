-- mata03.lua
-- Starts enemy group 69 when all players stand in the area. A variable of the stage makes sure this happens only once
-- per visit.
if be:MATisAllPlayer() == 1 and g_IFLG03 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-69")
    g_IFLG03 = 1
end
