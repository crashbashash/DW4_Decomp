-- matg03.lua
-- Starts enemy group 85 the first time a player enters or leaves the area, once per visit to the stage.
if g_IFLG04 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-85")
    g_IFLG04 = 1
end
