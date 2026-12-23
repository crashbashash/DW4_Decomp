-- hit_g_d2dktower.lua
-- Runs when one of the two towers (g_d2dktower) is hit. A normal blow takes 50 HP, a charged blow destroys it at
-- once. Only techniques like Freeze, Power Down, sleep and bind do nothing; fire, ice, thunder, dark and poison ones
-- hit like any blow. As long as a tower stands, its four enemy groups start again when beaten; its end sets flag 173
-- (tower 0) or 174 (tower 1), which stops that and keeps the tower away later.

-- The tower does not turn towards the player who hit it, as models otherwise do.
be:MDLsetDMGTurn(0)
if funcTechWazaHitCheck() == 1 then
-- 0: not a charged blow.
elseif funcTameWazaHitCheck() == 0 then
    be:MDLaddHp(-50)
    -- It already falls when fewer than 50 HP, less than one more blow, are left. Why not at 0 is not known.
    if be:MDLgetHp() >= 50 then
        be:MDLsetSeq("SQ_SDMG")
    else
        be:MDLsetSeq("SQ_DDMG")
    end
else
    -- A charged blow: the tower breaks up and vanishes, whatever HP it has.
    be:MDLsetSeq("SQ_DDMG")
end
