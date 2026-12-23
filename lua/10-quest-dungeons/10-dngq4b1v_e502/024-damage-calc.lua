-- hit_g_d2bkstone.lua
-- Works out a hit on the breakable stone: a normal blow takes 20 HP and a charged attack destroys it at once. Only
-- techniques that leave an effect (Freeze, Power Down, sleep, bind and the like) do nothing; fire, ice, thunder, dark
-- and poison techniques hit like any other blow. Then plays the small-hit or the destruction sequence.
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
