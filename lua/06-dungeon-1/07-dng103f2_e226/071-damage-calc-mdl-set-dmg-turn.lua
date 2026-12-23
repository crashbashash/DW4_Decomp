-- hit_g_box.lua
-- Works out a hit on a box: techniques that only leave an effect (Freeze, Power Down, sleep, bind and the like) do
-- nothing to it. Any other hit, also a fire, ice, thunder, dark or poison technique, takes 100 HP and plays its
-- damage sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
