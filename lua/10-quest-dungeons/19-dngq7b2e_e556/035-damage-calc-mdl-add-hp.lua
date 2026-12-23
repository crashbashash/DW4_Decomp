-- hit_g_d3bkwall.lua
-- Works out a player's hit on the breakable wall g_d3bkwall: techniques like Freeze, Power Down, sleep or bind do
-- nothing, any other normal hit takes 34 HP, and a charged blow takes all that is left. At 0 HP the wall breaks for
-- good; ded_g_d3bkwall.lua then sets flag 248 and takes away the g_dcap objects behind it.
be:MDLsetDMGTurn(0)
-- Only techniques of the kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) leave the wall unharmed;
-- fire, ice, thunder, dark and poison ones hit like any other blow.
if funcTechWazaHitCheck() == 1 then
else
    -- funcTameWazaHitCheck asks for the charged blow with the weapon (hit kind 20000).
    if funcTameWazaHitCheck() == 0 then
        -- The wall's full HP is not shown here; with 100 HP it would take three normal hits.
        be:MDLaddHp(-34)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        -- SQ_DDMG is the breaking: the wall falls apart and vanishes. ded_g_d3bkwall.lua sees to what follows.
        be:MDLsetSeq("SQ_DDMG")
    end
end
