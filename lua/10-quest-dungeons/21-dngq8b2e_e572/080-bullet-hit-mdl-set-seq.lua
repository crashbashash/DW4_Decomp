-- hit_g_dscrap.lua
-- Runs when a scrap object (g_dscrap) is hit. Only a thunder hit, also from a technique, destroys it (SQ_DDMG); any
-- other hit plays the small-hit sequence. Techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to
-- 40099) and attacks of enemies or traps (ENAT) do nothing. ded_g_dscrap.lua then sets a flag for the destroyed copy,
-- 181 plus its number.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
