-- hit_g_d2bkstone.lua
-- Runs when the breakable stone (g_d2bkstone) is hit: a hit caught by the technique check does nothing, others take
-- 20 HP or, if funcTameWazaHitCheck answers yes, all HP. It then plays a small-hit or a destroyed sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-20)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
