-- hit_g_d1bkwall.lua
-- When a breakable wall (g_d1bkwall) is hit, takes 34 HP from it, or all its HP if funcTameWazaHitCheck reports its
-- kind of hit, and plays the damage or the breaking sequence. Techniques do nothing to it.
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
