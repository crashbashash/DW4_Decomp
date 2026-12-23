-- hit_g_box.lua
-- Works out a hit on a box: techniques such as Freeze, Power Down, sleep and bind do nothing to it. Any other hit,
-- fire, ice, thunder, dark and poison techniques included, takes 100 HP and plays SQ_DDMG, in which the box breaks
-- up.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
