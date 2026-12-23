-- hit_g_rock02z02.lua
-- Runs when rock 2 is hit: only a player's shot harms it, and status techniques (Freeze, Power Down, sleep, bind and
-- the like) do nothing. Fire, ice, thunder, dark and poison techniques count like any other shot. A normal shot takes
-- 20 HP and breaks the rock once fewer than 20 are left; a charged one breaks it at once.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLTisPlayerBullet() == 0 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-20)
    if be:MDLgetHp() >= 20 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
