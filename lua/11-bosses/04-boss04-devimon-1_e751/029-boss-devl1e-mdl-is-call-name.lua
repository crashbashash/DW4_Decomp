-- wf1_f_devl1.lua
-- Called by sequences of Devimon (f_devl1) in the boss fight. When his attack SQ_ATCKON1 begins, it moves the
-- separate model f_devl1e to his place and then starts it; when he plays SQ_DROUND1 or SQ_DROUND2, which follow the
-- attack, it puts that model back to the middle of the arena. What f_devl1e and the two sequences look like is not
-- known.

-- at0, first call of SQ_ATCKON1. Action state g_act 3: this attack is running; only then can f_devl1e send Devimon
-- into SQ_DROUND1.
if be:MDLisCallName("at0") == 1 then
    g_act = 3
    -- f_devl1e takes Devimon's place and direction, so that its part of the attack starts from him.
    be:sd("MODELCTRL", "f_devl1e", 0, "MOVETRANS", be:MDLgetPosStr(0, 0, 0) .. "/" .. be:MDLgetRotStr(0, 0, 0))
    be:sd("MODELCTRL", "f_devl1e", 0, "SQ_WAIT")
-- at1, second call of the same attack: f_devl1e starts. Its own attack SQ_ATCK1 then calls bom_f_devl1e.lua, which
-- sends Devimon into SQ_DROUND1.
elseif be:MDLisCallName("at1") == 1 then
    be:sd("MODELCTRL", "f_devl1e", 0, "SQ_START")
-- wai, from SQ_DROUND1 and SQ_DROUND2: the attack is over. In state 1 Devimon can warp in once no e_mecha4bs is left
-- (p2w_f_devl1c.lua).
elseif be:MDLisCallName("wai") == 1 then
    g_act = 1
    -- Back to the middle of the arena, where start.lua created it, to stand there until the next attack.
    be:sd("MODELCTRL", "f_devl1e", 0, "MOVETRANS", "V<0.0,10.0,0.0>/V<0.0,0.0,0.0>")
    be:sd("MODELCTRL", "f_devl1e", 0, "SQ_WAIT")
end
