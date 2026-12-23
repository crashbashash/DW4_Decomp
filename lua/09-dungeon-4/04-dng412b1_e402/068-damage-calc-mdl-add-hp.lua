-- hit_g_d4bkwall.lua
-- Runs when a breakable wall is hit: an ordinary hit takes 34 HP, a charged one (funcTameWazaHitCheck) all that is
-- left. Only techniques like Freeze, Power Down, sleep and bind (kinds 40040 to 40099) do nothing; fire, ice,
-- thunder, dark and poison techniques hit like any other blow. The sequence played depends on whether the wall has HP
-- left.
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
