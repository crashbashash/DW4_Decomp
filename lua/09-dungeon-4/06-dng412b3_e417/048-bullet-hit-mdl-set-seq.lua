-- hit_g_dscrap.lua
-- Handles a hit on the scrap object g_dscrap: techniques and hits by the bullet ENAT are ignored, a thunder attack
-- destroys it, and any other hit only makes it shake.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
