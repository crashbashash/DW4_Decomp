-- hit_g_d3bkwall.lua
-- Runs when a player hits a breakable wall. A charged blow with the weapon destroys it at once, any other hit, also
-- by a fire, ice, thunder, dark or poison technique, takes 34 HP. Only techniques such as Freeze, Power Down, sleep
-- and bind (kinds 40040 to 40099) do nothing. When no HP is left it plays SQ_DDMG, which calls ded_g_d3bkwall.lua to
-- set the wall's flag.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    -- funcTameWazaHitCheck asks whether the hit was the charged blow (SQ_ATCKTM); 0 is any other hit.
    if funcTameWazaHitCheck() == 0 then
        -- How many HP the wall has, and so how many hits it takes, is not shown here.
        be:MDLaddHp(-34)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
