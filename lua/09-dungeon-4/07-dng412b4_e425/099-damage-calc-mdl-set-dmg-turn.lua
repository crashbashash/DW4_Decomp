-- hit_g_box.lua
-- When a box is hit, takes 100 HP from it and plays SQ_DDMG, the sequence that the wall g_d4bkwall plays when its HP
-- is used up. Hits by a technique do nothing to it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
