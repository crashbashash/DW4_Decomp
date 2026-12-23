-- hit_g_box.lua
-- Runs when a box is hit: a technique of the kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) has
-- no further effect here. Any other hit, also by a fire, ice, thunder, dark or poison technique, takes 100 HP from
-- the box and plays its damage sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
