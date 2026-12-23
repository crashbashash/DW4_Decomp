-- hit_g_box.lua
-- Runs when a player hits a box: techniques of the kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the
-- like) do nothing to it. Any other hit, also a fire, ice, thunder, dark or poison technique, takes 100 HP from it
-- and plays its damage sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
