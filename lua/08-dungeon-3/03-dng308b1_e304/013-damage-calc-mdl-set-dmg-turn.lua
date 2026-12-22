-- hit_g_box.lua
-- Runs when a box is hit: a hit by a technique has no further effect here, any other hit takes 100 HP from the box
-- and plays its damage sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
