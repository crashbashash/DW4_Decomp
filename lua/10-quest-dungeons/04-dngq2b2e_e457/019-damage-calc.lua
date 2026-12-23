-- hit_g_d2bkstone.lua
-- Runs when the breakable stone (g_d2bkstone) is hit. Techniques such as Freeze, Power Down, sleep or bind do
-- nothing; fire, ice, thunder, dark and poison techniques hit like any other blow. An ordinary blow takes 20 HP and a
-- charged blow all HP at once; then the stone plays its damage or its breaking sequence. Once it is destroyed,
-- ded_g_d2bkstone.lua sets flag 136, so that it is not placed again.

-- The stone does not turn towards the player who hit it.
be:MDLsetDMGTurn(0)
-- The hit was a technique of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): nothing happens.
-- Fire, ice, thunder, dark and poison techniques go on below.
if funcTechWazaHitCheck() == 1 then
else
    -- 0: not a charged blow.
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
