-- hit_g_box.lua, hit_g_ctower01z02.lua, hit_g_ctower02z02.lua, hit_g_ctower03z02.lua, hit_g_ctower04z02.lua,
-- hit_g_boxfield.lua
-- Runs when a box, a box field or one of the four control towers is hit: techniques like Freeze, Power Down, sleep or
-- bind (kinds 40040 to 40099) do nothing. Any other hit, also a fire, ice, thunder, dark or poison technique, takes
-- 100 HP and plays the destruction sequence at once.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
