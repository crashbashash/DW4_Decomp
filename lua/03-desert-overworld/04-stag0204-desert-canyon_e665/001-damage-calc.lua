-- hit_g_rock01z02.lua
-- Runs when rock 1 is hit: only a player's shot that is not a technique harms it. A normal shot takes 34 HP and
-- breaks the rock once fewer than 32 are left; a charged one breaks it at once.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif be:BLTisPlayerBullet() == 0 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-34)
    if be:MDLgetHp() >= 32 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
