-- bmi_f_devl1i.lua, bmf_f_devl1f.lua
-- Called by a sequence of the f_devl1f and f_devl1i models: makes the f_devl1b model with the same copy number play
-- SQ_DROUND1, if it is there and its position check is still 0.
local ramNo = be:MDLgetRamNo()
if ramNo == 0 then
    if be:MDLisLive("f_devl1b", ramNo) == 1 and g_bPosCheck0 == 0 then
        be:sd("MODELCTRL", "f_devl1b", ramNo, "SQ_DROUND1")
    end
elseif ramNo == 1 then
    if be:MDLisLive("f_devl1b", ramNo) == 1 and g_bPosCheck1 == 0 then
        be:sd("MODELCTRL", "f_devl1b", ramNo, "SQ_DROUND1")
    end
elseif ramNo == 2 and be:MDLisLive("f_devl1b", ramNo) == 1 and g_bPosCheck2 == 0 then
    be:sd("MODELCTRL", "f_devl1b", ramNo, "SQ_DROUND1")
end
