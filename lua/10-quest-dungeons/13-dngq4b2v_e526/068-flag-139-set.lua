-- ded_g_d2bkwall.lua
-- When one of the eight breakable walls (0 to 7) is destroyed, sets that wall's flag (139, 140 or 146 to 151), so
-- that it stays gone on a later visit. Also takes away the g_dcap objects, flat lids that hide the rooms behind the
-- walls. Where another wall of the same room was broken before, its lids are already gone and nothing is sent.
local local_0
-- Wall 0. Lids 0 to 7 hide the room it shares with walls 2 and 3 (flags 146 and 147).
if be:MDLgetRamNo() == 0 then
    be:FLGset(139, 1)
    if be:FLGisOn(146) ~= 1 and be:FLGisOn(147) ~= 1 then
        for ramNo = 0, 7 do
            -- SQ_DDMG makes a lid vanish, so that the room can be seen.
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
-- Wall 1. Lids 8 to 16 hide the room it shares with wall 5 (flag 149).
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(140, 1)
    if be:FLGisOn(149) ~= 1 then
        for ramNo = 8, 16 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
-- Wall 2 lies between two hidden rooms: lids 0 to 7, and lids 17 to 22, shared with wall 4 (flag 148).
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(146, 1)
    if be:FLGisOn(139) ~= 1 and be:FLGisOn(147) ~= 1 then
        for ramNo = 0, 7 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
    if be:FLGisOn(148) ~= 1 then
        for ramNo = 17, 22 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
-- Wall 3 lies between lids 0 to 7 and lids 23 to 30; the latter are shared with walls 5 and 6 (flags 149, 150).
elseif be:MDLgetRamNo() == 3 then
    be:FLGset(147, 1)
    if be:FLGisOn(139) ~= 1 and be:FLGisOn(146) ~= 1 then
        for ramNo = 0, 7 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
    if be:FLGisOn(149) ~= 1 and be:FLGisOn(150) ~= 1 then
        for ramNo = 23, 30 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
-- Wall 4 lies between lids 17 to 22 and lids 31 to 39; the latter are shared with wall 6 (flag 150).
elseif be:MDLgetRamNo() == 4 then
    be:FLGset(148, 1)
    if be:FLGisOn(146) ~= 1 then
        for ramNo = 17, 22 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
    if be:FLGisOn(150) ~= 1 then
        for ramNo = 31, 39 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
-- Wall 5 lies between lids 8 to 16 and lids 23 to 30.
elseif be:MDLgetRamNo() == 5 then
    be:FLGset(149, 1)
    if be:FLGisOn(140) ~= 1 then
        for ramNo = 8, 16 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
    if be:FLGisOn(147) ~= 1 and be:FLGisOn(150) ~= 1 then
        for ramNo = 23, 30 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
-- Wall 6 lies between lids 23 to 30 and lids 31 to 39.
elseif be:MDLgetRamNo() == 6 then
    be:FLGset(150, 1)
    if be:FLGisOn(147) ~= 1 and be:FLGisOn(149) ~= 1 then
        for ramNo = 23, 30 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
    if be:FLGisOn(148) ~= 1 then
        for ramNo = 31, 39 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
-- Wall 7. Lids 40 to 50 belong to it alone, so no other flag is asked for.
elseif be:MDLgetRamNo() == 7 then
    be:FLGset(151, 1)
    for ramNo = 40, 50 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
