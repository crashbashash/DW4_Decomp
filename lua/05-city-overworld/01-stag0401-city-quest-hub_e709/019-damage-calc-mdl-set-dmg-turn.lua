-- hit_g_minez04.lua, hit_g_box.lua, hit_g_boxfield.lua
-- Runs when a mine, a box or a field box is hit: the hit takes 100 HP and starts the object's destruction sequence.
-- Only techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099) do nothing; fire, ice, thunder,
-- dark and poison techniques hit like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
