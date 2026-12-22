-- hit_g_dscrap.lua
-- Runs when a g_dscrap object is hit by anything but a technique or a bullet named ENAT: a hit of the element thunder
-- plays SQ_DDMG, any other only the small-hit sequence.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
