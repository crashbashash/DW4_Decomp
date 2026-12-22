-- hit_g_d2dktower.lua
-- Works out what a hit does to the tower g_d2dktower: techniques do nothing, a normal hit takes 50 HP, and SQ_DDMG
-- plays once fewer than 50 are left. A hit that passes funcTameWazaHitCheck plays SQ_DDMG at once.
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
