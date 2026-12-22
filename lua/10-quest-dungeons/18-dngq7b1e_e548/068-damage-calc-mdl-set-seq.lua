-- hit_g_dcellwall.lua
-- Reacts to a hit on the g_dcellwall wall: a technique does nothing, a hit of the fire element plays the SQ_DDMG
-- damage sequence, and any other hit only the small-hit one.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLPgetAttackZokusei() == "fire" then
    be:MDLsetSeq("SQ_DDMG")
else
    be:MDLsetSeq("SQ_SDMG")
end
