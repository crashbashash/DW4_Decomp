-- hit_g_box.lua, hit_g_boxfield.lua
-- Works out a hit on a box or box field: techniques do nothing, any other hit takes 100 HP and plays its breaking
-- sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
