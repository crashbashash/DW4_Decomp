-- hit_g_box.lua
-- When a box is hit, takes 100 HP from it and plays its destruction sequence; hits by techniques do nothing. The box
-- does not turn when hit.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
