-- matg02.lua
-- Starts enemy group 65 the first time a player enters or leaves the area, once per visit to the stage.
if g_IFLG03 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-65")
    g_IFLG03 = 1
end
