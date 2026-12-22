-- hit_g_box.lua
-- When a box is hit, takes 100 HP from it and plays its destruction sequence, unless the hit was a technique, which
-- does nothing to it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
