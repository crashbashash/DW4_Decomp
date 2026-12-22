-- rl2_f_luce.lua
-- Called by a sequence of Lucemon to check whether a hit on f_luce2 has set g_dmgf. At the first check he goes on
-- waiting if not; if so, or at the second check in any case, he plays SQ_SWITCH7 and f_luce2 is switched off.
if be:MDLisCallName("chack") == 1 then
    if g_dmgf == 0 then
        be:MDLsetSeq("SQ_WAIT")
    else
        g_dmgf = 0
        be:MDLsetSeq("SQ_SWITCH7")
        be:sd("MODELCTRL", "f_luce2", 0, "SQ_SWOF")
    end
elseif be:MDLisCallName("chack1") == 1 then
    if g_dmgf == 0 then
        be:MDLsetSeq("SQ_SWITCH7")
        be:sd("MODELCTRL", "f_luce2", 0, "SQ_SWOF")
    else
        g_dmgf = 0
        be:MDLsetSeq("SQ_SWITCH7")
        be:sd("MODELCTRL", "f_luce2", 0, "SQ_SWOF")
    end
end
