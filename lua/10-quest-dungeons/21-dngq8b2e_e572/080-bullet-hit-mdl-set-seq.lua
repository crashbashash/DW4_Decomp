-- hit_g_dscrap.lua
-- When a scrap object (g_dscrap) is hit, chooses its reaction: a thunder hit plays SQ_DDMG, any other only the
-- small-hit sequence. Hits by techniques and by the bullet 'ENAT' are ignored.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
