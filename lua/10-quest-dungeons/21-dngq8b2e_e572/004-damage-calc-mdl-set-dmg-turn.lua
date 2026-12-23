-- hit_g_box.lua
-- When a box is hit, a technique such as Freeze, Power Down, sleep or bind does nothing further to it; any other hit,
-- also a fire, ice, thunder, dark or poison technique, takes 100 HP and plays the box's destruction sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
