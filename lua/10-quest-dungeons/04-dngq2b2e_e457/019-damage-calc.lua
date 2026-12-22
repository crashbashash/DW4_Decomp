-- hit_g_d2bkstone.lua
-- Works out a hit on the breakable stone (g_d2bkstone): techniques do nothing, other hits take 20 HP or, if
-- funcTameWazaHitCheck reports one, all HP. Then plays its damage or destruction sequence.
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
