-- hit_g_dtbkwall.lua
-- Runs when the breakable wall g_dtbkwall is hit: a normal hit takes 34 HP, a charged attack all that is left. Only
-- techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099) do nothing; fire, ice, thunder, dark
-- and poison ones hit like any other blow. It then plays the damage sequence, or the destruction sequence when no HP
-- remain.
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
