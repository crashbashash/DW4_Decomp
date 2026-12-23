-- hit_g_dcellwall.lua
-- Runs when the cell wall (g_dcellwall) is hit. Techniques like Freeze, Power Down, sleep or bind do nothing to it;
-- any other hit, also by a technique, breaks it only if its element is fire, otherwise the wall just plays its
-- small-hit reaction. Once it is destroyed, ded_g_dcellwall.lua sets flag 115, so that the wall is not put up again
-- when the stage is next loaded.
be:MDLsetDMGTurn(0)
-- 1 only for techniques of the kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): then nothing
-- happens. A fire technique is not among them and goes on to the test below.
if funcTechWazaHitCheck() == 1 then
-- Asks for the element with the function meant for an enemy's hit on a player; for a player's hit the usual one is
-- BLTgetAttributeStr. Why this one is used here is not known.
elseif be:BLPgetAttackZokusei() == "fire" then
    -- The wall breaks up and vanishes. No hit points are counted: one fire hit is enough.
    be:MDLsetSeq("SQ_DDMG")
else
    be:MDLsetSeq("SQ_SDMG")
end
