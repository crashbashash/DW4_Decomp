-- ded_g_d2bkwall.lua
-- Runs when one of the three breakable walls is destroyed: remembers it in flag 117, 118 or 119, so that start.lua
-- does not put the opened part back, and destroys the g_dcap objects, flat lids that hide the room behind the wall.
-- Walls 1 and 2 share one set of lids, which goes with the first of them to fall.
local local_0
-- Wall 0 has lids 0 to 10 for itself. With flag 117 on, start.lua does not put them there again.
if be:MDLgetRamNo() == 0 then
    be:FLGset(117, 1)
    for ramNo = 0, 10 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
-- Wall 1: with flag 118 on, start.lua does not put this wall there again.
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(118, 1)
    -- Flag 119 on means wall 2 fell earlier and has already taken the shared lids 11 to 33 away.
    if be:FLGisOn(119) ~= 1 then
        for ramNo = 11, 33 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
-- Wall 2: the same the other way round, with flag 119 for itself and flag 118 for wall 1.
elseif be:MDLgetRamNo() == 2 then
    be:FLGset(119, 1)
    if be:FLGisOn(118) ~= 1 then
        for ramNo = 11, 33 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
end
