-- hit_g_rock02z01.lua
-- Runs when the rock is hit; only hits by players count. An ordinary hit takes 20 HP and plays the small hurt
-- sequence, or the final one (SQ_DDMG, breaking up) when less than 20 HP are left; a charged blow breaks the rock at
-- once.
be:MDLsetDMGTurn(0)
-- Techniques of kinds 40040 to 40099 do nothing to the rock.
if funcTechWazaHitCheck() == 1 then
elseif be:BLTisPlayerBullet() == 0 then
-- Not a charged blow with the weapon (kind 20000).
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
