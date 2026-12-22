-- hit_g_bush01z01.lua
-- Runs when a bush is hit: an ordinary hit takes 50 HP and plays a small hit or, below 50 HP left, the destruction; a
-- hit that funcTameWazaHitCheck recognises destroys it at once, and techniques are left to their own check.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
