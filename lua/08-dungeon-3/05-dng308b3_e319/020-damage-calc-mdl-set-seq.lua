-- hit_g_dcellwall.lua
-- Runs when a g_dcellwall wall is hit: a technique does nothing to it, a hit with the fire element destroys it, and
-- any other hit only makes it shake off a small hit.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLPgetAttackZokusei() == "fire" then
    be:MDLsetSeq("SQ_DDMG")
else
    be:MDLsetSeq("SQ_SDMG")
end
