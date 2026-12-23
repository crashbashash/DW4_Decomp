-- bmh_f_devl1h.lua
-- Called by a sequence of the f_devl1h model in the Devimon fight: makes the f_devl1b with the same copy number play
-- SQ_DROUND1, if it is there and its g_bPosCheck is 0. An f_devl1b is what an e_mecha4bs turns into. For copy 0 it
-- never happens, because of a misspelt variable. bom_f_devl1e.lua does the same for Devimon himself. What f_devl1h is
-- and what SQ_DROUND1 shows on an f_devl1b is not known.
local ramNo = be:MDLgetRamNo()
-- Misspelt: RamNof is never set in this script, ramNo is meant. So the branch for copy 0 is not taken.
if RamNof == 0 then
    if be:MDLisLive("f_devl1b", ramNo) == 1 and g_bPosCheck0 == 0 then
        be:sd("MODELCTRL", "f_devl1b", ramNo, "SQ_DROUND1")
    end
elseif ramNo == 1 then
    -- g_bPosCheck0 to 2 belong to f_devl1b copies 0 to 2 and are 0 when the fight begins. They are changed elsewhere;
    -- what the value stands for is not known.
    if be:MDLisLive("f_devl1b", ramNo) == 1 and g_bPosCheck1 == 0 then
        be:sd("MODELCTRL", "f_devl1b", ramNo, "SQ_DROUND1")
    end
elseif ramNo == 2 and be:MDLisLive("f_devl1b", ramNo) == 1 and g_bPosCheck2 == 0 then
    be:sd("MODELCTRL", "f_devl1b", ramNo, "SQ_DROUND1")
end
