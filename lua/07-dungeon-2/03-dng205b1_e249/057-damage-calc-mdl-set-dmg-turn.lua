-- hit_g_box.lua
-- Runs when a box is hit: techniques like Freeze, Power Down, sleep and bind do nothing to it. Any other hit, also a
-- fire, ice, thunder, dark or poison technique, takes 100 HP and breaks the box at once, without a check of the HP
-- left.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
