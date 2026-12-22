-- hit_g_dscrap.lua
-- Runs when a g_dscrap object is hit: a thunder hit plays its sequence SQ_DDMG, any other only the small damage
-- sequence. Techniques and the bullet named ENAT have no effect.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
