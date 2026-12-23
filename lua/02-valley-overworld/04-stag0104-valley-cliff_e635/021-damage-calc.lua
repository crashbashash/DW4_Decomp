-- hit_g_cannon01.lua
-- Runs when one of the cannons is hit: a hit takes 50 HP and plays the damage sequence that fits the HP left. Only
-- techniques such as Freeze, Power Down, sleep and bind do nothing here; fire, ice, thunder, dark and poison
-- techniques hit like any other blow.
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
