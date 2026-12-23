-- hit_g_dcellwall.lua
-- Runs when a cell wall (g_dcellwall) is hit: techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to
-- 40099) do nothing. A hit with the fire element, also from a technique, destroys the wall (SQ_DDMG); any other hit
-- only plays the small damage sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLPgetAttackZokusei() == "fire" then
    be:MDLsetSeq("SQ_DDMG")
else
    be:MDLsetSeq("SQ_SDMG")
end
