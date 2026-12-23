-- hit_g_boxfield.lua, hit_g_box.lua
-- Works out a hit on a box: only techniques such as Freeze, Power Down, sleep and bind do nothing. Any other hit,
-- also a fire, ice, thunder, dark or poison technique, takes 100 HP and plays the box's destruction at once.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
