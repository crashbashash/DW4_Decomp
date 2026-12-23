-- hit_g_dscrap.lua
-- Runs when one of the two g_dscrap objects of this stage is hit: a thunder attack, also a thunder technique,
-- destroys it, any other only makes it show a small hit. Techniques such as Freeze, Power Down, sleep and bind (kinds
-- 40040 to 40099) and attacks of enemies or traps (ENAT) have no effect. Once destroyed, its flag (248 or 249) keeps
-- it from being put there again.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
