-- tr2_r_drail01.lua
-- Called by a sequence of the rail model: makes the Trailmon with the same number as the rail stop on the call 'stp'
-- and play its moving sequence on the call 'sta'.
local ramNo = be:MDLgetRamNo()
if be:MDLisCallName("stp") == 1 then
    be:sd("MODELCTRL", "g_dtrailmon", ramNo, "SQ_STOP")
elseif be:MDLisCallName("sta") == 1 then
    be:sd("MODELCTRL", "g_dtrailmon", ramNo, "SQ_B3TRIL01")
end
