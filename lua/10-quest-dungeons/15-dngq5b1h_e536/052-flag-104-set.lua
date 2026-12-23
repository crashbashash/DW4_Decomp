-- ded_g_d1bkwall.lua
-- When one of the four breakable walls (g_d1bkwall) breaks up, sets its flag, 104 to 107, so that start.lua does not
-- put it there again, and removes the g_dcap objects, flat lids that hid the room behind it. For walls 0 and 1 the
-- lids are removed only if the door button of that side has not already done so (flag 102 or 103).
local local_0
if be:MDLgetRamNo() == 0 then
    -- Flag 104: wall 0 is broken. start.lua then leaves out the wall and its lids.
    be:FLGset(104, 1)
    -- Flag 102: door 0 was opened with its button (hit_g_dwbutton1.lua), which has removed the same two lids.
    if be:FLGisOn(102) ~= 1 then
        for ramNo = 0, 1 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 1 then
    -- Flag 105: wall 1 is broken.
    be:FLGset(105, 1)
    -- Flag 103: door 1 was opened with its button, which has removed these two lids.
    if be:FLGisOn(103) ~= 1 then
        for ramNo = 2, 3 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
    end
elseif be:MDLgetRamNo() == 2 then
    -- Flag 106: wall 2 is broken. Its room has 20 lids and no door button that could have removed them.
    be:FLGset(106, 1)
    for ramNo = 4, 23 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
elseif be:MDLgetRamNo() == 3 then
    -- Flag 107: wall 3 is broken; the same with the 20 lids of its room.
    be:FLGset(107, 1)
    for ramNo = 24, 43 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
