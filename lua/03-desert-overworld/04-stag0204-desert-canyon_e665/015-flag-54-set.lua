-- br4_g_ctower04z02.lua
-- Runs when control tower 4 breaks and sets flag 54, which records that it is destroyed; the area script for the
-- button checks flags 51 to 54, one for each of the four towers.
if be:FLGisOn(54) == 0 then
    be:FLGset(54, 1)
end
