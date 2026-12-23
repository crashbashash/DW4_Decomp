-- hit_g_box.lua
-- Runs when a box is hit: the hit takes 100 HP from it and plays its breaking sequence. Only techniques of kinds
-- 40040 to 40099, such as Freeze, Power Down, sleep and bind, do nothing; fire, ice, thunder, dark and poison
-- techniques hit like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
