-- sof_f_luce.lua
-- Called by sequences of Lucemon: switches f_luce2, the second model of the fight, which players can hit and which
-- has HP of its own, on or off. ON comes from SQ_SWICTH2 (spelled so in the game), OFF from SQ_ATCKOF, SQ_ATCKON,
-- SQ_SWITCH1, SQ_SWITCH5 and SQ_SWITCH6. What f_luce2 looks like is not known.
if be:MDLisCallName("OFF") == 1 then
    be:sd("MODELCTRL", "f_luce2", 0, "SQ_SWOF", 0)
elseif be:MDLisCallName("ON") == 1 then
    be:sd("MODELCTRL", "f_luce2", 0, "SQ_SWON", 0)
end
