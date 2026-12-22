-- hit_g_dcellwall.lua
-- Works out a hit on a g_dcellwall wall: techniques do nothing, a hit of the fire element plays SQ_DDMG, and any
-- other hit only plays the small damage sequence. No HP are taken here.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLPgetAttackZokusei() == "fire" then
    be:MDLsetSeq("SQ_DDMG")
else
    be:MDLsetSeq("SQ_SDMG")
end
