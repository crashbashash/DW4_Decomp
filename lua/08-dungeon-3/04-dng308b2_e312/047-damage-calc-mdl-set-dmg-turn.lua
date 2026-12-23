-- hit_g_box.lua
-- When a player hits a box, techniques such as Freeze, Power Down, sleep and bind do nothing to it; any other hit,
-- also a fire, ice, thunder, dark or poison technique, takes 100 HP from the box and plays its damage sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
