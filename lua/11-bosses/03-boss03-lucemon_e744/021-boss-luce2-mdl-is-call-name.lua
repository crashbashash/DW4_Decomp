-- sof_f_luce.lua
-- Called by sequences of Lucemon: switches the second model of the fight, f_luce2, on or off, depending on the call
-- name (ON or OFF).
if be:MDLisCallName("OFF") == 1 then
    be:sd("MODELCTRL", "f_luce2", 0, "SQ_SWOF", 0)
elseif be:MDLisCallName("ON") == 1 then
    be:sd("MODELCTRL", "f_luce2", 0, "SQ_SWON", 0)
end
