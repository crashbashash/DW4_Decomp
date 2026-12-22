-- hit_g_cannon01.lua
-- When a g_cannon01 cannon is hit, takes 50 HP from it unless the hit was a technique, then plays its small-hit
-- sequence, or SQ_DDMG if fewer than 50 HP are left.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
