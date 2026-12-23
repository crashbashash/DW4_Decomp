-- lp1_f_devl3.lua
-- Called by Devimon's sequence SQ_FLY2, with the word left: puts the separate model f_devl32, which start.lua
-- creates, at Devimon's own place and direction and plays its sequence SQ_BACK. fp1_f_devl3.lua and sm1_f_devl3.lua
-- do the same with other sequences during SQ_FLY and SQ_FLY1. What f_devl32 looks like and what SQ_BACK shows is not
-- known.
if be:MDLisCallName("left") == 1 then
    be:sd("MODELCTRL", "f_devl32", 0, "MOVETRANS", be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
    be:sd("MODELCTRL", "f_devl32", 0, "SQ_BACK")
-- Does exactly the same as left. SQ_FLY2 is only known to call with left; why there are two words is not known.
elseif be:MDLisCallName("right") == 1 then
    be:sd("MODELCTRL", "f_devl32", 0, "MOVETRANS", be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
    be:sd("MODELCTRL", "f_devl32", 0, "SQ_BACK")
end
