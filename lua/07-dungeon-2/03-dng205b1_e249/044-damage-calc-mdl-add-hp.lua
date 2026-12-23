-- hit_g_d2bkstone.lua
-- Works out the damage when one of the two stones (g_d2bkstone) is hit: techniques like Freeze, Power Down, sleep and
-- bind do nothing, any other hit, also a fire, ice, thunder, dark or poison technique, takes 20 HP, and a charged
-- blow with the weapon destroys it at once. A destroyed stone sets flag 129 or 130 (ded_g_d2bkstone.lua) and does not
-- stand there again. What the stones block is not known.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    -- funcTameWazaHitCheck asks whether the hit was the charged blow; 0 means it was not.
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-20)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
end
