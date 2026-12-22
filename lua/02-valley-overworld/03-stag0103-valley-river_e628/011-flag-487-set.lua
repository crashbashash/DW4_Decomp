-- hit_g_shelfz06.lua
-- Runs when one of the two factory shelves is hit: it loses HP and, when destroyed, sets flag 487 or 488. Once flags
-- 481 to 488 are all on, the bombs and the dumper are destroyed and flag 489 is set.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:FLGisOn(489) == 0 then
    if be:MDLgetRamNo() == 0 then
        if be:FLGisOn(487) == 0 then
            be:MDLaddHp(-35)
            if be:MDLgetHp() == 65 then
                be:MDLsetSeq("SQ_SDMG01")
            elseif be:MDLgetHp() == 30 then
                be:MDLsetSeq("SQ_MDMG01")
            elseif be:MDLgetHp() <= 0 then
                be:FLGset(487, 1)
                be:MDLsetSeq("SQ_LDMG01")
                if be:FLGisOn(481) == 1 and be:FLGisOn(482) == 1 and be:FLGisOn(483) == 1 and be:FLGisOn(484) == 1 and be:FLGisOn(485) == 1 and be:FLGisOn(486) == 1 and be:FLGisOn(487) == 1 and be:FLGisOn(488) == 1 and be:FLGisOn(489) == 0 then
                    be:sd("MODELCTRL", "g_annihilativebomz06", 1, "SQ_SWON", 30)
                    be:sd("MODELCTRL", "g_annihilativebomz06", 0, "SQ_SWON", 30)
                    be:sd("MODELCTRL", "g_annihilativebomz06", 1, "SQ_DEAD", 150)
                    be:sd("MODELCTRL", "g_annihilativebomz06", 0, "SQ_DEAD", 150)
                    be:sd("MODELCTRL", "g_dumperz06", 0, "SQ_DDMG", 150)
                    be:FLGset(489, 1)
                end
            end
        end
    elseif be:MDLgetRamNo() == 1 and be:FLGisOn(488) == 0 then
        be:MDLaddHp(-35)
        if be:MDLgetHp() == 65 then
            be:MDLsetSeq("SQ_SDMG01")
        elseif be:MDLgetHp() == 30 then
            be:MDLsetSeq("SQ_MDMG01")
        elseif be:MDLgetHp() <= 0 then
            be:FLGset(488, 1)
            be:MDLsetSeq("SQ_LDMG01")
            if be:FLGisOn(481) == 1 and be:FLGisOn(482) == 1 and be:FLGisOn(483) == 1 and be:FLGisOn(484) == 1 and be:FLGisOn(485) == 1 and be:FLGisOn(486) == 1 and be:FLGisOn(487) == 1 and be:FLGisOn(488) == 1 and be:FLGisOn(489) == 0 then
                be:sd("MODELCTRL", "g_annihilativebomz06", 1, "SQ_SWON", 30)
                be:sd("MODELCTRL", "g_annihilativebomz06", 0, "SQ_SWON", 30)
                be:sd("MODELCTRL", "g_annihilativebomz06", 1, "SQ_DEAD", 150)
                be:sd("MODELCTRL", "g_annihilativebomz06", 0, "SQ_DEAD", 150)
                be:sd("MODELCTRL", "g_dumperz06", 0, "SQ_DDMG", 150)
                be:FLGset(489, 1)
            end
        end
    end
else
end
