-- hit_g_d4bkwall.lua
-- Runs when a breakable wall (g_d4bkwall) is hit: a hit takes 34 HP, one that passes the funcTameWazaHitCheck test
-- takes all that is left. Only techniques like Freeze, Power Down, sleep and bind do nothing; fire, ice, thunder,
-- dark and poison ones hit like any other blow. Plays the small damage sequence, or SQ_DDMG once no HP is left.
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
