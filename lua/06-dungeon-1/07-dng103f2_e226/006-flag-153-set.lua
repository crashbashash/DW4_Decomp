-- ded_g_dtbkwall.lua
-- When one of the two breakable walls (g_dtbkwall) is destroyed, sets flag 153 for wall 0 or flag 154 for wall 1, so
-- that it is not placed again. If it is the first of the two, the four g_dcap objects, flat lids that hide the room
-- behind the walls, are taken away too.
local local_0
-- Neither wall was broken before. Both walls lead to the same hidden room, so the first one to break uncovers it;
-- after that the lids are already gone.
if be:FLGisOn(153) + be:FLGisOn(154) == 0 then
    for ramNo = 0, 3 do
        -- SQ_DDMG makes a lid break up and vanish.
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
end
-- Which copy of the wall broke. start.lua places wall 0 only while flag 153 is off, wall 1 only while 154 is off.
if be:MDLgetRamNo() == 0 then
    be:FLGset(153, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(154, 1)
end
