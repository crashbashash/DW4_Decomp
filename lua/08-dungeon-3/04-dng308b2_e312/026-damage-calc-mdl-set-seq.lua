-- hit_g_dcellwall.lua
-- Runs when a cell wall (g_dcellwall) is hit: techniques do nothing, a hit with the fire element plays the SQ_DDMG
-- sequence, and any other hit only the small-hit sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLPgetAttackZokusei() == "fire" then
    be:MDLsetSeq("SQ_DDMG")
else
    be:MDLsetSeq("SQ_SDMG")
end
