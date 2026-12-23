-- hit_g_d2dktower.lua
-- Runs when the tower g_d2dktower is hit. Techniques such as Freeze, Power Down, sleep and bind (kinds 40040 to
-- 40099) do nothing, a charged blow destroys it at once, any other hit, also a fire or ice technique, takes 50 HP. As
-- long as the tower stands, enemy group 6 comes again each time it is beaten; its destruction sets flag 137 (tower
-- destroyed), which ends that.

-- The tower does not turn towards the player who hit it.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
-- funcTameWazaHitCheck asks for the charged blow (kind 20000).
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    -- It already falls with fewer than 50 HP left, not only at 0. Why the limit is 50 is not known.
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        -- The tower breaks up and vanishes; ded_g_d2dktower.lua then sets flag 137.
        be:MDLsetSeq("SQ_DDMG")
    end
else
    be:MDLsetSeq("SQ_DDMG")
end
