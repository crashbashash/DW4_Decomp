-- hit_g_rock01z01.lua
-- Runs when a rock of the first kind (g_rock01z01) is hit. A player's ordinary hit takes 34 HP and plays a small hit
-- or, with less than 32 HP left, the break; a charged blow breaks it at once. Fire, ice, thunder, dark and poison
-- techniques count as ordinary hits. Techniques such as Freeze, Power Down, sleep and bind, and hits that are not a
-- player's, do nothing.
be:MDLsetDMGTurn(0)
-- True only for kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): nothing happens. Fire, ice,
-- thunder, dark and poison techniques hit like any other blow.
if funcTechWazaHitCheck() == 1 then
elseif be:BLTisPlayerBullet() == 0 then
-- funcTameWazaHitCheck asks for the charged blow (kind 20000). 0: it was another hit.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-34)
    -- The limit is 32 although a hit takes 34; the reason is not known.
    if be:MDLgetHp() >= 32 then
        be:MDLsetSeq("SQ_SDMG")
    else
        -- SQ_DDMG is the end of the rock: it breaks up and vanishes.
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
