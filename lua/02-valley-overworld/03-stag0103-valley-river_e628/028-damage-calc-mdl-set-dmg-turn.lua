-- hit_x_bltnumemisz01.lua
-- Runs when a Nume missile is itself hit: a technique does nothing, any other hit takes 100 HP from it and plays its
-- destruction sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
