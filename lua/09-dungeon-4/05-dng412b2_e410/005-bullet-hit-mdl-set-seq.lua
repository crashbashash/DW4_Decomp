-- hit_g_dscrap.lua
-- Runs when a scrap object is hit. Techniques such as Freeze, Power Down, sleep or bind (kinds 40040 to 40099) and
-- the attacks of enemies and traps do nothing to it. Any other hit of the element thunder, also a thunder technique,
-- plays its breaking-up sequence, after which it stays gone; all other hits only make it react with the small-hit
-- sequence.

-- The scrap does not turn towards the one who hit it.
be:MDLsetDMGTurn(0)
-- ENAT is the name of hits by enemies and traps (kinds 70000 and up).
if funcTechWazaHitCheck() == 0 and be:MDLgetBulletName() ~= "ENAT" then
    -- The element of the hit. No hit points are taken here, so only thunder can break the scrap.
    if be:BLPgetAttackZokusei() == "thunder" then
        -- Breaks up; ded_g_dscrap.lua then sets the flag of this copy, from 284 on, so that it stays gone.
        be:MDLsetSeq("SQ_DDMG")
    else
        be:MDLsetSeq("SQ_SDMG")
    end
end
