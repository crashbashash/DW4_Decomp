-- hit_g_d2dktower.lua
-- Works out the damage when one of the two towers (g_d2dktower) is hit: techniques like Freeze, Power Down, sleep and
-- bind do nothing, any other hit, also a fire or ice technique, takes 50 HP, and a charged blow with the weapon
-- brings it down at once. While a tower stands, its enemy groups (5 and 10 to 12 for tower 0, 8 and 13 to 15 for
-- tower 1) begin anew when beaten, so their doors stay shut.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
-- funcTameWazaHitCheck asks whether the hit was the charged blow; 0 means it was not.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    -- It falls as soon as fewer than 50 HP are left, not only at 0. Why is not known.
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        -- The tower breaks up. Its script ded_g_d2dktower.lua then sets flag 131 (tower 0) or 132 (tower 1).
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
