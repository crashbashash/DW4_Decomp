-- hit_g_box.lua
-- When a box is hit: breaks it at once by taking 100 HP, unless the hit was a technique of kinds 40040 to 40099
-- (Freeze, Power Down, sleep, bind and the like), which does nothing to it. Fire, ice, thunder, dark and poison
-- techniques break it like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
