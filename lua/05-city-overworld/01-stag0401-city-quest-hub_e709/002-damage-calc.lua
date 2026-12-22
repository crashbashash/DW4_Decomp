-- hit_g_cannon02.lua
-- Runs when cannon 2 is hit: unless the hit was a technique, the cannon loses 25 HP and plays its small-hit sequence,
-- or its destruction sequence once no HP are left.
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
