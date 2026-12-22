-- hit_g_cannon01.lua
-- Runs when cannon 1 is hit: unless the hit was a technique, the cannon loses 50 HP and plays its small-hit sequence,
-- or its destruction sequence once fewer than 50 HP are left.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
