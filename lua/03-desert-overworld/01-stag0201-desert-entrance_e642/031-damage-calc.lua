-- hit_g_rock02z02.lua
-- Runs when a rock is hit: techniques such as Freeze, Power Down, sleep and bind, and hits that no player made, do
-- nothing here. A player's charged blow with the weapon destroys it at once, and any other hit by a player, also a
-- fire, ice, thunder, dark or poison technique, takes 20 HP. It breaks as soon as fewer than 20 HP are left.
be:MDLsetDMGTurn(0)
-- A technique of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like): nothing happens. Other
-- techniques hit like any blow.
if funcTechWazaHitCheck() == 1 then
-- The hit was not made by a player: nothing happens either.
elseif be:BLTisPlayerBullet() == 0 then
-- Not the charged blow (kind PCCA, SQ_ATCKTM), so an ordinary hit.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-20)
    -- With fewer than 20 HP left it breaks now, even if some HP remain. Why it does not wait for 0 is not known.
    if be:MDLgetHp() >= 20 then
        be:MDLsetSeq("SQ_SDMG")
    else
        -- SQ_DDMG: it breaks up and vanishes.
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
