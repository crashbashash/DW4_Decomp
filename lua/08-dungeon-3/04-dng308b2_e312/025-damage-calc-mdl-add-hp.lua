-- hit_g_d3bkwall.lua
-- Runs when a breakable wall is hit: techniques do nothing, a hit that passes the funcTameWazaHitCheck test takes all
-- its HP, any other hit takes 34. Then plays the small-hit sequence, or the SQ_DDMG sequence when no HP are left.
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
