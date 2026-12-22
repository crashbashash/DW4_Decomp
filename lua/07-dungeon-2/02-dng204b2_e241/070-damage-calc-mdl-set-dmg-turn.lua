-- hit_g_box.lua
-- When a box is hit by anything but a technique, takes 100 HP from it and plays its destruction sequence; techniques
-- do nothing to it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
