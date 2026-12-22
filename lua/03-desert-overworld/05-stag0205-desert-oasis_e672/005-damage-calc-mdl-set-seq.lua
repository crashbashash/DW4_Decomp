-- hit_g_eneplugz02.lua, hit_g_woodencasez02.lua
-- Runs when an energy plug or a wooden case is hit. A technique does nothing; a hit that funcTameWazaHitCheck does
-- not recognise takes 50 HP and plays the small-hit or the SQ_DDMG sequence by the HP left, any other plays SQ_DDMG
-- at once.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
