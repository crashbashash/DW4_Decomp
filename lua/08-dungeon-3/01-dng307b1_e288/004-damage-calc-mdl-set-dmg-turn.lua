-- hit_g_box.lua
-- Runs when a box is hit: unless the hit was a technique, the box loses 100 HP and plays its destruction sequence.
-- Techniques do nothing to it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
