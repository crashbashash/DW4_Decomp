-- hit_g_box.lua
-- When a box is hit, takes 100 HP from it and plays its damage sequence, unless the hit was a technique: techniques
-- do nothing to boxes.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
