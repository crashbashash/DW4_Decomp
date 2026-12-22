-- hit_g_box.lua
-- When a box is hit: a technique does nothing to it, any other hit takes 100 HP from it and plays its damage sequence
-- SQ_DDMG.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
