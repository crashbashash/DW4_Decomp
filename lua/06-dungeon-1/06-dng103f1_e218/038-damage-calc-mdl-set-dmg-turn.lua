-- hit_g_box.lua
-- Runs when a box is hit: takes 100 HP from it and plays SQ_DDMG, with which the box breaks up and vanishes. Fire,
-- ice, thunder, dark and poison techniques count like any other blow; only techniques such as Freeze, Power Down,
-- sleep and bind (kinds 40040 to 40099) do nothing to it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
