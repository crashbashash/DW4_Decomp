-- hit_g_dscrap.lua
-- When a scrap object is hit by something other than a technique or an 'ENAT' bullet, makes it react: a thunder hit
-- plays SQ_DDMG, any other element only the small-hit sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
