-- rl2_f_luce.lua
-- Called by Lucemon's sequences SQ_CHACK and SQ_CHACK1 while f_luce2, the second model of the fight, can be hit. If
-- g_dmgf shows a hit at the first check, he plays SQ_SWITCH7 at once and f_luce2 is switched off; otherwise he waits,
-- and the second check does the same in any case. So a hit only ends this phase sooner. What SQ_SWITCH7 shows is not
-- known.
if be:MDLisCallName("chack") == 1 then
    -- g_dmgf: 0 no hit on f_luce2 noted yet, otherwise one was. It is put back to 0 for the next time. Which script
    -- sets it is not shown here.
    if g_dmgf == 0 then
        be:MDLsetSeq("SQ_WAIT")
    else
        g_dmgf = 0
        be:MDLsetSeq("SQ_SWITCH7")
        -- SQ_SWOF switches f_luce2 off, so that this chance to hit it is over.
        be:sd("MODELCTRL", "f_luce2", 0, "SQ_SWOF")
    end
elseif be:MDLisCallName("chack1") == 1 then
    -- Last check: both branches end the wait in the same way; the second only clears g_dmgf as well.
    if g_dmgf == 0 then
        be:MDLsetSeq("SQ_SWITCH7")
        be:sd("MODELCTRL", "f_luce2", 0, "SQ_SWOF")
    else
        g_dmgf = 0
        be:MDLsetSeq("SQ_SWITCH7")
        be:sd("MODELCTRL", "f_luce2", 0, "SQ_SWOF")
    end
end
