-- gen_f_devl3.lua
-- Called by Devimon's sequences when he is about to bring in the two f_devl31 models or put up a barrier: does so
-- only if neither f_devl31 is there, or not both barrier objects are; otherwise he just waits. The f_devl31 are two
-- separate models that join the fight and are sent away again by chk_f_devl31.lua; what they look like is not known.

-- BALL: called by SQ_BALLBK, SQ_BALLFR and SQ_BBALL, the sequences that bring in the two f_devl31.
if be:MDLisCallName("BALL") == 1 then
    if be:MDLisLive("f_devl31", 0) == 0 and be:MDLisLive("f_devl31", 1) == 0 then
        -- The two appear 60 apart, 30 to either side of Devimon's middle line, moved 30 along his y and 100 along his
        -- z axis. The first comes after 86 frames, the second 20 frames later.
        be:sd("MODELCTRL", "f_devl31", 0, "GENERATE", "f_devl3/I<0>/" .. be:MDLgetPosStr(-30, 30, 100) .. "/V<0.0,0.0,0.0>/SQ_ENTR", 86)
        be:sd("MODELCTRL", "f_devl31", 1, "GENERATE", "f_devl3/I<0>/" .. be:MDLgetPosStr(30, 30, 100) .. "/V<0.0,0.0,0.0>/SQ_ENTR", 106)
    else
        be:sd("MODELCTRL", "f_devl3", 0, "SQ_WAIT")
    end
-- WALLBK, WALLFR and BWALL come from SQ_BARRIERBK, SQ_BARRIERFR and SQ_BARRIER. Each makes the same check and differs
-- only in the barrier sequence that follows; how these look different is not known.
elseif be:MDLisCallName("WALLBK") == 1 then
    -- x_042fmagc01a is an object of the barrier, in two copies; hits on it do no damage. Only when both still stand
    -- does he put up no new one.
    if be:MDLisLive("x_042fmagc01a", 0) == 1 and be:MDLisLive("x_042fmagc01a", 1) == 1 then
        be:sd("MODELCTRL", "f_devl3", 0, "SQ_WAIT")
    else
        be:sd("MODELCTRL", "f_devl3", 0, "SQ_BARRIERBK1")
    end
elseif be:MDLisCallName("WALLFR") == 1 then
    if be:MDLisLive("x_042fmagc01a", 0) == 1 and be:MDLisLive("x_042fmagc01a", 1) == 1 then
        be:sd("MODELCTRL", "f_devl3", 0, "SQ_WAIT")
    else
        be:sd("MODELCTRL", "f_devl3", 0, "SQ_BARRIERFR1")
    end
elseif be:MDLisCallName("BWALL") == 1 then
    if be:MDLisLive("x_042fmagc01a", 0) == 1 and be:MDLisLive("x_042fmagc01a", 1) == 1 then
        be:sd("MODELCTRL", "f_devl3", 0, "SQ_WAIT")
    else
        be:sd("MODELCTRL", "f_devl3", 0, "SQ_BARRIER1")
    end
end
