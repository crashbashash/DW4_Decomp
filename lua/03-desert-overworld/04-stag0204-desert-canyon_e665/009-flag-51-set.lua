-- br1_g_ctower01z02.lua
-- Runs when control tower 1 breaks and sets flag 51, which records that it is destroyed; the area script for the
-- button checks flags 51 to 54, one for each of the four towers.
if be:FLGisOn(51) == 0 then
    be:FLGset(51, 1)
end
