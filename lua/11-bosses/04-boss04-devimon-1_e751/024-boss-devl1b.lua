-- bmh_f_devl1h.lua
-- Called by a sequence of the f_devl1h model: makes the f_devl1b model with the same copy number play SQ_DROUND1 if
-- its position check is 0. For copy 0 this never happens, as the script tests a misspelt variable.
local ramNo = be:MDLgetRamNo()
if RamNof == 0 then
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
