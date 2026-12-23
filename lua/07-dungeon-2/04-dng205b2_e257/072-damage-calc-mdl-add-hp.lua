-- hit_g_d2bkstone.lua
-- Runs when one of the seven breakable stones (g_d2bkstone) is hit. A normal blow takes 20 HP, a charged blow breaks
-- it at once. Techniques such as Freeze, Power Down, sleep and bind do nothing; fire, ice, thunder, dark and poison
-- ones hit like any other blow. When it breaks, ded_g_d2bkstone.lua sets its flag (166 to 172), so that the stage
-- start does not put it there again.

-- The stone does not turn towards the player who hit it, as models otherwise do.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
else
    -- 0: not a charged blow.
    if funcTameWazaHitCheck() == 0 then
        be:MDLaddHp(-20)
    else
        be:MDLaddHp(-be:MDLgetHp())
    end
    if be:MDLgetHp() > 0 then
        be:MDLsetSeq("SQ_SDMG")
    else
        -- The stone breaks up and vanishes.
        be:MDLsetSeq("SQ_DDMG")
    end
end
