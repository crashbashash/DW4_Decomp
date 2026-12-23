-- hit_g_d2dktower.lua
-- Runs when one of the two dark towers is hit. Techniques like Freeze, Power Down, sleep and bind (kinds 40040 to
-- 40099) do nothing. A charged blow destroys it at once; any other hit, also a fire, ice, thunder, dark or poison
-- technique, takes 50 HP and destroys it when fewer than 50 are left. While a tower stands, the enemy groups tied to
-- it start again each time they are beaten.

-- The tower does not turn towards the one who hit it, as a model otherwise does at each hit.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
-- funcTameWazaHitCheck asks whether the hit is a charged blow with the weapon (kind 20000, PCCA).
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        -- SQ_DDMG is the breaking up. When the tower dies, ded_g_d2dktower.lua sets flag 169 (tower 0) or 170 (tower
        -- 1).
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
