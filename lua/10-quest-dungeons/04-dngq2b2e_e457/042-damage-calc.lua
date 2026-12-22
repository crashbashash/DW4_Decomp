-- hit_g_d2bkwall.lua
-- When a breakable wall is hit, takes 34 HP from it, or all it has left if funcTameWazaHitCheck recognises the hit,
-- and plays the damage or the breaking sequence. Hits by a technique do nothing.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-34)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
