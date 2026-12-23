-- hit_g_d2bkwall.lua
-- Runs when one of the two breakable walls (g_d2bkwall) is hit. An ordinary blow takes 34 HP, a charged blow all it
-- has left, so that it breaks at once. Techniques such as Freeze, Power Down, sleep and bind do nothing; fire, ice,
-- thunder, dark and poison ones hit like any blow. Then the wall plays its damage or its breaking sequence; what its
-- breaking changes is in ded_g_d2bkwall.lua.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    -- funcTameWazaHitCheck asks whether the hit was a charged blow; 0 is an ordinary one.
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
