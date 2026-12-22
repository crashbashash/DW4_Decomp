-- hit_g_d3bkwall.lua
-- When a breakable wall is hit, takes 34 HP from it, or all its HP if the helper funcTameWazaHitCheck recognises the
-- hit, and plays the small-hit or the destroyed sequence. Hits by a technique do nothing.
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
