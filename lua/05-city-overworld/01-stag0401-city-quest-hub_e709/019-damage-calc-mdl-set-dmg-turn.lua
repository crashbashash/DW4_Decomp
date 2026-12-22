-- hit_g_minez04.lua, hit_g_box.lua, hit_g_boxfield.lua
-- Runs when a mine, a box or a field box is hit: any hit that is not a technique takes 100 HP and starts the object's
-- destruction sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
