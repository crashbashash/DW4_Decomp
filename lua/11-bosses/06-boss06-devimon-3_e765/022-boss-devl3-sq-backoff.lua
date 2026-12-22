-- wgt_f_devl3.lua
-- Called by a sequence of Devimon's model: moves him a small step backwards with the backing-off sequence and
-- remembers this direction, so that his sideways steps use the matching sequences.
if not g_FBSwitch then
    g_FBSwitch = 0
end
g_FBSwitch = 0
be:MDLsetSeq("SQ_BACKOFF")
be:sd("MODELCTRL", "f_devl3", 0, "MOVETRANS", be:MDLgetPosStr(0, 0, 0.3) .. "/" .. be:MDLgetRotStr(0, 0, 0))
