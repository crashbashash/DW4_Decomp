-- br3_g_ctower03z02.lua
-- Runs when control tower 3 breaks and sets flag 53, which records that it is destroyed; the area script for the
-- button checks flags 51 to 54, one for each of the four towers.
if be:FLGisOn(53) == 0 then
    be:FLGset(53, 1)
end
