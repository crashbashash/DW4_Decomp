-- hit_g_boxfield.lua
-- Runs when a box is hit: a hit takes 100 HP from it and plays its breaking sequence SQ_DDMG, after which the box
-- vanishes. Only techniques of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) do nothing to it;
-- fire, ice, thunder, dark and poison techniques hit like any other blow.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-100)
    be:MDLsetSeq("SQ_DDMG")
end
