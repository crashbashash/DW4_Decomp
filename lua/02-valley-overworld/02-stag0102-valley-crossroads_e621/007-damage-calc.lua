-- hit_g_rock02z01.lua
-- Runs when a rock of the second kind (g_rock02z01) is hit. A player's normal hit takes 20 HP and shakes the rock, or
-- breaks it when fewer than 20 HP are left; a charged blow breaks it at once. Fire, ice, thunder, dark and poison
-- techniques hit like any other blow; only techniques such as Freeze, Power Down, sleep and bind, and hits that are
-- not a player's, do nothing.

-- The rock does not turn towards the one who hit it.
be:MDLsetDMGTurn(0)
-- The branches for techniques such as Freeze, Power Down, sleep or bind and for a hit that is not a player's are
-- empty: the rock stays as it is.
if funcTechWazaHitCheck() == 1 then
elseif be:BLTisPlayerBullet() == 0 then
-- funcTameWazaHitCheck asks whether it was the charged blow; 0 is a normal hit.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-20)
    if be:MDLgetHp() >= 20 then
        -- SQ_SDMG is a small hit, the rock only shakes; SQ_DDMG below breaks it up and it vanishes.
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
