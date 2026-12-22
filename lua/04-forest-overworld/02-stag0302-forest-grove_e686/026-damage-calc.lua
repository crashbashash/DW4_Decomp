-- hit_g_cannon01.lua
-- Runs when a cannon is hit: any hit that is not a technique takes 50 HP from it and plays its small-hit sequence, or
-- the SQ_DDMG one when less than 50 HP are left. Techniques do nothing.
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
