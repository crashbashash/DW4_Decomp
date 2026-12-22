-- matt07.lua
-- When no player is left in the area, sets g_cellMovable to 2, the variable by which the moving cells' scripts know
-- whether a cell may move.
if be:MATisPlayer() ~= 1 then
    g_cellMovable = 2
end
