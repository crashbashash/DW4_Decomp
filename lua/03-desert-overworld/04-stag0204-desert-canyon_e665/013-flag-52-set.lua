-- br2_g_ctower02z02.lua
-- Runs when control tower 2 breaks and sets flag 52, which records that it is destroyed; the area script for the
-- button checks flags 51 to 54, one for each of the four towers.
if be:FLGisOn(52) == 0 then
    be:FLGset(52, 1)
end
