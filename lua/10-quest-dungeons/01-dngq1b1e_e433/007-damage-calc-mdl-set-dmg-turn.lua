-- hit_g_box.lua
-- Runs when a box is hit: unless the hit was a technique, takes 100 HP from the box and plays its damage sequence.
-- Techniques do nothing to it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
