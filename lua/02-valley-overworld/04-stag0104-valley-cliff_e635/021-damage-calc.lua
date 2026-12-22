-- hit_g_cannon01.lua
-- Runs when one of the cannons is hit: any hit that is not handled as a technique takes 50 HP and plays the damage
-- sequence that fits the HP left.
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
