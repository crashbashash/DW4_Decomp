-- hit_g_rock02z02.lua
-- Works out a hit on a g_rock02z02 rock. Techniques that only leave an effect (Freeze, Power Down, sleep, bind and
-- the like) and hits that do not come from a player do nothing. An ordinary hit, also a fire, ice, thunder, dark or
-- poison technique, takes 20 HP, and the rock breaks once fewer than 20 are left; a charged blow breaks it at once.
-- What the rock blocks is not shown in this stage's scripts.
be:MDLsetDMGTurn(0)
-- An effect technique (kinds 40040 to 40099: Freeze, Power Down, sleep, bind and the like), or below it a hit not
-- made by a player: the branches are empty, nothing happens.
if funcTechWazaHitCheck() == 1 then
elseif be:BLTisPlayerBullet() == 0 then
-- 0 means it was not a charged blow, so an ordinary hit.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-20)
    if be:MDLgetHp() >= 20 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
-- A charged blow breaks the rock whatever HP it has left.
else
    be:MDLsetSeq("SQ_DDMG")
end
