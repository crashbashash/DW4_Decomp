-- bmi_f_devl1i.lua, bmf_f_devl1f.lua
-- Called by a sequence of the models f_devl1f and f_devl1i in the Devimon fight: makes the f_devl1b with the same
-- copy number, 0 to 2, play SQ_DROUND1 if it is there and its g_bPosCheck is still 0. An f_devl1b is what an
-- e_mecha4bs turns into. bom_f_devl1e.lua does the same for Devimon himself. What f_devl1f and f_devl1i are and what
-- SQ_DROUND1 shows on an f_devl1b is not known.
local ramNo = be:MDLgetRamNo()
if ramNo == 0 then
    -- There is one g_bPosCheck for each copy, 0 when the fight begins. It is changed elsewhere; what it stands for is
    -- not known.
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
