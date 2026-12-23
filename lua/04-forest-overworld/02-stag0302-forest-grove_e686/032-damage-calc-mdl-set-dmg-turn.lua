-- hit_g_box.lua, hit_g_boxfield.lua
-- Runs when a box is hit: a hit takes 100 HP from it and plays its SQ_DDMG sequence. Only techniques such as Freeze,
-- Power Down, sleep and bind (kinds 40040 to 40099) do nothing; fire, ice, thunder, dark and poison techniques hit
-- like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
