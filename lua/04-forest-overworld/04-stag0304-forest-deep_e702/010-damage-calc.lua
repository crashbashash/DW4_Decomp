-- hit_g_cannon02.lua
-- When a g_cannon02 cannon is hit, takes 25 HP from it unless the hit was a technique, then plays its small-hit
-- sequence, or SQ_DDMG once no HP are left.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-25)
    if be:MDLgetHp() >= 1 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
