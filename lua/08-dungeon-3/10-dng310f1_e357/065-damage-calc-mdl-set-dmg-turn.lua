-- hit_g_box.lua
-- Runs when a box is hit: techniques such as Freeze, Power Down, sleep or bind (kinds 40040 to 40099) do nothing to
-- it. Any other hit, also a fire, ice, thunder, dark or poison technique, takes a fixed 100 HP and plays SQ_DDMG,
-- with which the box breaks up and vanishes.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
