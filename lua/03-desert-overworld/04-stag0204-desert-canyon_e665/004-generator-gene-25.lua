-- matg00.lua
-- Starts enemy group 25 the first time a player enters or leaves the area, once per visit to the stage.
if g_IFLG01 ~= 1 then
    be:sd("GENERATER", nil, -1, "START", "GENE-25")
    g_IFLG01 = 1
end
