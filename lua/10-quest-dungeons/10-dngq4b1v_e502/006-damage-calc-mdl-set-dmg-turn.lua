-- hit_g_box.lua
-- When the box is hit, takes 100 HP from it and plays its destruction sequence. Only techniques that leave an effect
-- (Freeze, Power Down, sleep, bind and the like) do nothing; fire, ice, thunder, dark and poison techniques hit like
-- any other blow. The box does not turn when hit.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
