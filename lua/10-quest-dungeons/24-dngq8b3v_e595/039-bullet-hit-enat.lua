-- hit_g_dscrap.lua
-- Reacts to a hit on a scrap object: a thunder hit plays the sequence SQ_DDMG, any other element only the small
-- damage sequence. Techniques and the bullet ENAT have no effect.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
