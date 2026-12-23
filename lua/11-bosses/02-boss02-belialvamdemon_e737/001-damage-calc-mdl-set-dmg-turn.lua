-- hit_g_box.lua
-- Runs when a box is hit: techniques that only leave an ailment (Freeze, Power Down, sleep, bind and the like) do
-- nothing to it. Any other hit, also a fire, ice, thunder, dark or poison technique, takes 100 HP and plays its
-- destruction sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
