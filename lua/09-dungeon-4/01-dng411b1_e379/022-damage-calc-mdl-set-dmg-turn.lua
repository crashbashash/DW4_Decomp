-- hit_g_box.lua
-- When a box is hit, takes 100 HP from it and plays its damage sequence, unless the hit was a technique of kinds
-- 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): those do nothing to boxes. Fire, ice, thunder, dark
-- and poison techniques hit like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
