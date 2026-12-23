-- hit_g_dcellwall.lua
-- Reacts to a hit on the g_dcellwall wall: techniques of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and
-- the like) do nothing. Any other hit, also by a fire, ice, thunder, dark or poison technique, counts: one of the
-- fire element plays the SQ_DDMG damage sequence, the rest only the small-hit one.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLPgetAttackZokusei() == "fire" then
    be:MDLsetSeq("SQ_DDMG")
else
    be:MDLsetSeq("SQ_SDMG")
end
