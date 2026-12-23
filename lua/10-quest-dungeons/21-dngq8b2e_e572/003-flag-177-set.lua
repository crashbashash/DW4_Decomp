-- ded_g_d4bkwall.lua
-- Called when one of the four breakable walls breaks up: sets the flag of that wall (177 to 180) so that it stays
-- broken on later visits. It also removes the g_dcap objects, flat lids that hide the room behind the wall, unless
-- they are already gone.

-- Walls 0 and 3 hide the same room, under lids 0 to 7. If the other wall is already broken, the lids are gone.
if be:MDLgetRamNo() == 0 then
    be:FLGset(177, 1)
    if be:FLGisOn(180) ~= 1 then
        for ramNo = 0, 7 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
-- Walls 1 and 2 have lids of their own, 8 to 12 and 13 to 18.
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(178, 1)
    -- Flag 186: a player has already been in the area of matg09.lua, which takes away all lids from 8 to 18.
    if be:FLGisOn(186) ~= 1 then
        for ramNo = 8, 12 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(179, 1)
    if be:FLGisOn(186) ~= 1 then
        for ramNo = 13, 18 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 3 then
    be:FLGset(180, 1)
    if be:FLGisOn(177) ~= 1 then
        for ramNo = 0, 7 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
end
