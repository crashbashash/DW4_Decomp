-- hit_g_box.lua
-- When a box is hit, a technique does nothing further to it; any other hit takes 100 HP and plays the box's
-- destruction sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
