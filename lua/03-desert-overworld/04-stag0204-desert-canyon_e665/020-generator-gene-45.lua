-- matg01.lua
-- Starts enemy group 45 the first time a player enters or leaves the area, once per visit to the stage.
if g_IFLG02 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-45")
    g_IFLG02 = 1
end
