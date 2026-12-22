-- hit_g_d2dktower.lua
-- When a tower (g_d2dktower) is hit, takes 50 HP from it and plays its breaking sequence once fewer than 50 are left;
-- a hit that funcTameWazaHitCheck recognises breaks it at once. Hits by a technique do nothing.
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
