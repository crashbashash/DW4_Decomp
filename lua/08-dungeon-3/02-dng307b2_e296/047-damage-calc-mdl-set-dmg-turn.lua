-- hit_g_box.lua
-- When a box is hit, takes 100 HP from it and plays SQ_DDMG, so that it breaks up at the first hit, whatever HP is
-- left. Only techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099) do nothing; fire, ice,
-- thunder, dark and poison techniques break it like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
