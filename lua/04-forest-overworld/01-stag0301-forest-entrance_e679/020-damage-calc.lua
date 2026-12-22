-- hit_g_rock02z03.lua
-- Works out a hit on a rock of the second kind: techniques and hits that fail the player-bullet check do nothing,
-- others take 20 HP until it breaks, and a hit that funcTameWazaHitCheck recognises breaks it at once.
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
