-- hit_g_cannon02.lua
-- Runs when a cannon of type 2 is hit: status techniques (Freeze, Power Down, sleep, bind and the like) do nothing;
-- any other hit, also by fire, ice, thunder, dark and poison techniques, takes 25 HP. The cannon plays its small-hit
-- sequence while it has HP left, otherwise its destruction sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    be:MDLaddHp(-25)
    if be:MDLgetHp() >= 1 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
