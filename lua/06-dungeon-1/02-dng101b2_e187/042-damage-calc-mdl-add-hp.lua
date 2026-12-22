-- hit_g_d1bkwall.lua
-- Works out a hit on the breakable wall g_d1bkwall: an ordinary hit takes 34 HP, one that funcTameWazaHitCheck
-- recognises takes all of them, and a technique does nothing. The wall breaks when no HP are left.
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
