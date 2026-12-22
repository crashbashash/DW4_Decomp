-- hit_g_dcellwall.lua
-- Runs when a g_dcellwall, a breakable wall, is hit. A technique is left to the shared helper; otherwise a fire
-- attack plays the wall's SQ_DDMG sequence and any other attack only the small-hit sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLPgetAttackZokusei() == "fire" then
    be:MDLsetSeq("SQ_DDMG")
else
    be:MDLsetSeq("SQ_SDMG")
end
