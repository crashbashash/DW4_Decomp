-- hit_g_dscrap.lua
-- When a g_dscrap object is hit by a thunder attack, plays SQ_DDMG, the sequence the wall g_d4bkwall plays when its
-- HP is used up; other elements only give the small hit sequence. Techniques and the bullet ENAT have no effect.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
