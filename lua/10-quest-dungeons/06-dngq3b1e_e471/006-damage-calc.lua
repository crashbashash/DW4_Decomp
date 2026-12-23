-- hit_g_dcellwall.lua
-- Runs when a g_dcellwall, a breakable wall, is hit. Techniques that only leave an effect (kinds 40040 to 40099:
-- Freeze, Power Down, sleep, bind and the like) do nothing here. Otherwise a fire attack, also a fire technique,
-- plays the wall's SQ_DDMG sequence and any other attack, such as ice, thunder, dark or poison techniques, only the
-- small-hit sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLPgetAttackZokusei() == "fire" then
    be:MDLsetSeq("SQ_DDMG")
else
    be:MDLsetSeq("SQ_SDMG")
end
