-- hit_x_bltnumemisz01.lua
-- Runs when a Nume missile is itself hit: a status technique such as Freeze, Power Down, sleep or bind does nothing,
-- any other hit, fire or ice techniques included, takes 100 HP from it and plays its destruction sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
