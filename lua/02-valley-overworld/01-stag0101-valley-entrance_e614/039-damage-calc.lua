-- hit_g_rock02z01.lua
-- Runs when a rock (g_rock02z01) is hit. Techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to 40099)
-- and anything that is not a player's attack do nothing. A charged blow breaks it at once; any other hit, also a
-- fire, ice, thunder, dark or poison technique, takes 20 HP, and the rock breaks when fewer than 20 are left.

-- The rock does not turn towards the one who hit it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLTisPlayerBullet() == 0 then
-- Not a charged blow: takes 20 HP. With enough left for another such hit it only shakes, otherwise it breaks.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-20)
    if be:MDLgetHp() >= 20 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
-- A charged blow: breaks at once.
else
    be:MDLsetSeq("SQ_DDMG")
end
