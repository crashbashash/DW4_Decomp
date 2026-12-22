-- hit_g_d2bkstone.lua
-- When the stone g_d2bkstone is hit, takes 20 HP from it, or all its HP if funcTameWazaHitCheck recognises the hit,
-- and plays SQ_SDMG while HP remain, otherwise SQ_DDMG. Hits by a technique do nothing.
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
