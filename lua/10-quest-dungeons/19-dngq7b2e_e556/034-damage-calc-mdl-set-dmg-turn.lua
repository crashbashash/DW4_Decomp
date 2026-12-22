-- hit_g_box.lua
-- Works out a hit on a box: a technique does nothing, any other hit takes 100 HP and plays the box's damage sequence
-- SQ_DDMG.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
