-- sm1_f_devl3.lua
-- Called by a sequence of Devimon's model for its left or right side: puts the separate model f_devl32 at the
-- position and rotation given by Devimon's model and plays its SQ_NEXTATCK sequence.
if be:MDLisCallName("left") == 1 then
    be:sd("MODELCTRL", "f_devl32", 0, "MOVETRANS", be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
    be:sd("MODELCTRL", "f_devl32", 0, "SQ_NEXTATCK")
elseif be:MDLisCallName("right") == 1 then
    be:sd("MODELCTRL", "f_devl32", 0, "MOVETRANS", be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
    be:sd("MODELCTRL", "f_devl32", 0, "SQ_NEXTATCK")
end
