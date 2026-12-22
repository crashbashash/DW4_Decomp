-- matt03.lua
-- When no player is left in the area, marks the moving cell as ready to move (g_cellMovable). The scripts that move
-- the cell need this mark, so the players must have left the area before it can move again.
if be:MATisPlayer() ~= 1 then
    g_cellMovable = 1
end
