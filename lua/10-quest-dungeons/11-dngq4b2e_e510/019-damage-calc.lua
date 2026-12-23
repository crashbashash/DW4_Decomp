-- hit_g_d2bkwall.lua
-- Works out a hit on the breakable wall: a normal blow takes 34 HP, a charged attack all that is left. Only
-- techniques such as Freeze, Power Down, sleep and bind do nothing; fire, ice, thunder, dark and poison techniques
-- hit like any other blow. Then plays the small-hit sequence, or the destruction sequence when no HP remain.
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
