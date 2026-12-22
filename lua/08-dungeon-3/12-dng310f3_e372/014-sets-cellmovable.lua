-- matt04.lua
-- When no player is left in the area, sets g_cellMovable to 1, which readies the moving cell for its next trip: the
-- one that sets flag 188 or, when that flag is on, the one that clears it.
if be:MATisPlayer() ~= 1 then
    g_cellMovable = 1
end
