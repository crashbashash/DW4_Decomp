-- hit_g_box.lua
-- Runs when a box is hit: techniques of the kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) do
-- nothing. Any other hit, also by fire, ice, thunder, dark and poison techniques, takes 100 HP from the box and plays
-- its breaking-hit sequence SQ_DDMG.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
