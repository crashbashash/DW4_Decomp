-- hit_g_dscrap.lua
-- Runs when a scrap object (g_dscrap) is hit. Only a thunder attack destroys it, thunder techniques included; other
-- blows, also fire, ice, dark and poison techniques, just shake it with the small hit sequence. Techniques such as
-- Freeze, Power Down, sleep and bind, and attacks of enemies or traps (ENAT), do nothing. When it breaks up,
-- ded_g_dscrap.lua sets the flag of that copy.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    if be:BLPgetAttackZokusei() == "thunder" then
        -- SQ_DDMG: it breaks up and vanishes.
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
