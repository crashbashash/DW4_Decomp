-- matt07.lua
-- When no player is left in the area, sets g_cellMovable to 2, which readies moving cell 1 for its next trip: over to
-- its other side (matt09.lua) or back again (matt08.lua). The value 1, set by matt04.lua, does the same for moving
-- cell 0.
if be:MATisPlayer() ~= 1 then
    g_cellMovable = 2
end
