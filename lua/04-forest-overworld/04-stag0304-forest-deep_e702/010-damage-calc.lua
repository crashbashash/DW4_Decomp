-- hit_g_cannon02.lua
-- When a g_cannon02 cannon is hit, takes 25 HP from it, then plays its small-hit sequence, or SQ_DDMG once no HP are
-- left. Only techniques of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) do nothing; fire, ice,
-- thunder, dark and poison techniques hit like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-25)
    if be:MDLgetHp() >= 1 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
