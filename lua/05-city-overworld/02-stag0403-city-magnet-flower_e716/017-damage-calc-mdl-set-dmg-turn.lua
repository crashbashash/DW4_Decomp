-- hit_g_box.lua, hit_g_minez04.lua, hit_g_boxfield.lua
-- Works out a hit on a box, a mine or a box field. Only techniques like Freeze, Power Down, sleep and bind (kinds
-- 40040 to 40099) do nothing. Any other hit, also by fire, ice, thunder, dark and poison techniques, takes 100 HP and
-- plays the damage sequence SQ_DDMG.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
