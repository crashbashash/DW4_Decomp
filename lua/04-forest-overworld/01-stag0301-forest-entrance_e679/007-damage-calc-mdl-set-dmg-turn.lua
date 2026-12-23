-- hit_g_box.lua, hit_g_boxfield.lua
-- Works out a hit on a box or box field: only techniques such as Freeze, Power Down, sleep and bind do nothing; any
-- other hit, also by a fire, ice, thunder, dark or poison technique, takes 100 HP and plays its breaking sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
