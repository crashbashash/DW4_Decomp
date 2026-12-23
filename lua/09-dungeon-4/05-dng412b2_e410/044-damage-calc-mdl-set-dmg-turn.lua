-- hit_g_box.lua
-- When a box is hit, takes 100 HP from it and plays its breaking-up sequence, after which it vanishes. Only
-- techniques such as Freeze, Power Down, sleep and bind do nothing to it; fire, ice, thunder, dark and poison
-- techniques hit it like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
