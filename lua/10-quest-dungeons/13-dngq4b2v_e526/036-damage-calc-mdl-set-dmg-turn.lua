-- hit_g_box.lua
-- Runs when a box is hit: unless the technique check catches the hit, the box loses 100 HP and plays its damage
-- sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
