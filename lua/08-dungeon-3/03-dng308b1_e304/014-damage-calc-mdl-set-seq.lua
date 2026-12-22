-- hit_g_dcellwall.lua
-- Runs when the cell wall (g_dcellwall) is hit: unless the technique check applies, a fire attack plays the sequence
-- SQ_DDMG and any other attack only the small-hit reaction.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLPgetAttackZokusei() == "fire" then
    be:MDLsetSeq("SQ_DDMG")
else
    be:MDLsetSeq("SQ_SDMG")
end
