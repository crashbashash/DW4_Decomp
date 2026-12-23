-- hit_g_box.lua
-- Runs when a box is hit: the box loses 100 HP and plays SQ_DDMG, so it breaks up and vanishes. Only techniques such
-- as Freeze, Power Down, sleep and bind (kinds 40040 to 40099) do nothing to it; fire, ice, thunder, dark and poison
-- techniques hit like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
