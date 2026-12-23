-- hit_g_dscrap.lua
-- Runs when a g_dscrap object of the stage is hit. A thunder hit, also a thunder technique, destroys it (SQ_DDMG);
-- any other, also a fire, ice, dark or poison technique, only makes it play the small damage sequence. Techniques
-- like Freeze, Power Down, sleep and bind and attacks of enemies or traps (ENAT) do nothing. What the object looks
-- like is not known.

-- The object does not turn towards the one who hit it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    -- The element of the hit. Once destroyed, ded_g_dscrap.lua sets the flag of this copy (248 plus its number).
    if be:BLPgetAttackZokusei() == "thunder" then
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
