-- hit_g_dscrap.lua
-- Runs when one of the g_dscrap objects is hit: a thunder attack destroys it, any other only makes it show a small
-- hit. Techniques and the bullet ENAT have no effect.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
