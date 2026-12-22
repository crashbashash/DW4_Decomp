-- hit_g_box.lua, hit_g_boxfield.lua
-- Runs when a box is hit: any hit that is not a technique takes 100 HP from it and plays its SQ_DDMG sequence.
-- Techniques do nothing.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
