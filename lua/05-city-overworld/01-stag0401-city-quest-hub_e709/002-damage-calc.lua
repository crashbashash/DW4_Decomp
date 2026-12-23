-- hit_g_cannon02.lua
-- Runs when cannon 2 is hit: the cannon loses 25 HP and plays its small-hit sequence, or its destruction sequence
-- once no HP are left. Only techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099) do nothing;
-- fire, ice, thunder, dark and poison techniques hit like any other blow.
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
