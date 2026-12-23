-- hit_g_d1bkwall.lua
-- Runs when one of the breakable walls (g_d1bkwall) is hit. Techniques that only bring an effect (Freeze, Power Down,
-- sleep, bind and the like) do nothing to it, a charged blow with the weapon breaks it at once, and any other hit,
-- also a fire or ice technique, takes 34 HP. When no HP are left it breaks up, and ded_g_d1bkwall.lua then sets the
-- wall's flag (104 to 110) so that it is not placed again.

-- The wall does not turn towards the player who hit it, as models otherwise do at each hit.
be:MDLsetDMGTurn(0)
-- Techniques of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): no damage and no reaction. Fire,
-- ice, thunder, dark and poison techniques hit like any other blow.
if funcTechWazaHitCheck() == 1 then
else
    -- Asks for the charged blow (kind 20000, PCCA). 0 is any other hit, such as a plain blow.
    if funcTameWazaHitCheck() == 0 then
        -- A fixed amount, whatever the weapon or the player's strength. The wall's full HP is not in the scripts
        -- shown.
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
