-- hit_g_d2bkstone.lua
-- Works out the damage when a breakable stone is hit: 20 HP for an ordinary hit, all its HP for a charged one,
-- nothing for techniques of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like). Fire, ice, thunder,
-- dark and poison techniques hit like any other blow. The sequence played depends on whether any HP are left.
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
