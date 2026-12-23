-- hit_g_rock01z03.lua
-- Works out a hit on a rock of the first kind (g_rock01z03). Techniques such as Freeze, Power Down, sleep and bind,
-- and hits that do not come from a player, do nothing. A normal hit, also by a fire, ice, thunder, dark or poison
-- technique, takes 34 HP and breaks the rock when fewer than 32 are left, and a charged blow breaks it at once.
be:MDLsetDMGTurn(0)
-- Only kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) end here without any effect; fire, ice,
-- thunder, dark and poison techniques hit like any other blow.
if funcTechWazaHitCheck() == 1 then
-- A hit that no player made, such as an enemy's, does nothing either.
elseif be:BLTisPlayerBullet() == 0 then
-- funcTameWazaHitCheck asks whether the hit was a charged blow; 0 means it was not.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-34)
    -- Asked after the 34 HP are taken. Why the limit is 32 and not 34 or 0 is not known.
    if be:MDLgetHp() >= 32 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    -- A charged blow: the rock breaks at once, however many HP it has left.
    be:MDLsetSeq("SQ_DDMG")
end
