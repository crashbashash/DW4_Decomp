-- hit_g_rock02z03.lua
-- Works out a hit on a rock of the second kind (g_rock02z03). Techniques of kinds 40040 to 40099 (Freeze, Power Down,
-- sleep, bind and the like) and hits that do not come from a player do nothing. A normal hit, also one by a fire,
-- ice, thunder, dark or poison technique, takes 20 HP and breaks the rock when fewer than 20 are left, and a charged
-- blow breaks it at once.
be:MDLsetDMGTurn(0)
-- Only techniques of kinds 40040 to 40099 (Freeze, Power Down, sleep, bind and the like) end here without effect.
-- Fire, ice, thunder, dark and poison techniques hit like any other blow.
if funcTechWazaHitCheck() == 1 then
-- A hit that no player made, such as an enemy's, does nothing either.
elseif be:BLTisPlayerBullet() == 0 then
-- funcTameWazaHitCheck asks whether the hit was a charged blow; 0 means it was not.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-20)
    -- Asked after the 20 HP are taken: the rock breaks when what is left is less than one more normal hit.
    if be:MDLgetHp() >= 20 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    -- A charged blow: the rock breaks at once, however many HP it has left.
    be:MDLsetSeq("SQ_DDMG")
end
