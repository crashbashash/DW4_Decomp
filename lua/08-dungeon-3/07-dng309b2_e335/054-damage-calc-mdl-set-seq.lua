-- hit_g_dcellwall.lua
-- When the cell wall is hit, plays the sequence SQ_DDMG if the attack's element is fire, and only the small-hit
-- sequence for any other. Hits by a technique do nothing.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLPgetAttackZokusei() == "fire" then
    be:MDLsetSeq("SQ_DDMG")
else
    be:MDLsetSeq("SQ_SDMG")
end
