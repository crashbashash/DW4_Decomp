-- hit_g_box.lua
-- Runs when a box is hit: a technique does nothing to it, any other hit takes a fixed 100 HP and plays the box's
-- damage sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
