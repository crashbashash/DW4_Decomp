-- hit_g_d2bkwall.lua
-- Works out a hit on a breakable wall (g_d2bkwall): techniques do nothing, a normal blow takes 34 HP, and a hit that
-- passes the funcTameWazaHitCheck test destroys it at once.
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
