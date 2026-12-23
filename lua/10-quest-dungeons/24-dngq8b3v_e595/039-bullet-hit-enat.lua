-- hit_g_dscrap.lua
-- Works out a hit on one of the g_dscrap objects, scrap by their name: thunder, also from a technique, destroys it,
-- any other element only makes it play its small damage sequence. Freeze, Power Down, sleep, bind and the like and
-- the attacks of enemies and traps (ENAT) do nothing. When it is destroyed, ded_g_dscrap.lua sets the flag of that
-- copy, 248 plus its number; what 248 and 249 lead to is not known.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    -- The element of the blow. Fire, ice, thunder, dark and poison techniques get this far like any other blow, so a
    -- thunder technique destroys the scrap.
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
