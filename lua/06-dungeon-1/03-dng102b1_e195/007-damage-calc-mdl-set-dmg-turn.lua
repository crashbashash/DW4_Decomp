-- hit_g_box.lua
-- Runs when a player hits a box: techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099) do
-- nothing to it. Any other hit, also a fire, ice, thunder, dark or poison technique, takes 100 HP from it and plays
-- SQ_DDMG, the sequence in which it breaks up and vanishes.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
