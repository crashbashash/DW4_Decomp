-- hit_g_dscrap.lua
-- Runs when a scrap heap is hit: techniques and the bullet ENAT do nothing; a thunder attack plays the sequence
-- SQ_DDMG, any other hit only the one for a small hit.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
