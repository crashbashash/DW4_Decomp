-- hit_g_box.lua
-- Works out a hit on a box: techniques do nothing to it, any other hit takes 100 HP and plays its damage sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
