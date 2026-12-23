-- hit_g_box.lua
-- Runs when a box is hit: the box loses 100 HP and breaks up at once (SQ_DDMG), whatever HP it has left. Only
-- techniques of the kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) do nothing; fire, ice,
-- thunder, dark and poison techniques hit like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
