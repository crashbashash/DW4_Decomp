-- hit_g_lever01z02.lua
-- Runs when the lever behind the breakable wall is hit: switches it on, once, and starts whatever flags 46 to 48
-- name. In this stage only flag 48 is ever set, by the start script, so the lever moves the passage g_movepass02z02
-- and lets players through. Flags 46 (another passage) and 47 (a lift) are set by no script of this stage.
be:MDLsetDMGTurn(0)
-- The lever works only while it has HP; the 100 taken below keep it from being used again.
if be:MDLgetHp() > 0 then
    local shootRamNo = be:BLTgetShootRamNo()
    local playerName = be:SYSgetPlayerName(shootRamNo)
    -- The player who hit the lever goes back to standing.
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:MDLaddHp(-100)
    -- Flags 46 to 48 tell the lever what to move; each is cleared once used. No script of this stage sets 46.
    if be:FLGisOn(46) == 1 then
        be:sd("MODELCTRL", "g_movepass01z02", 0, "SQ_SWON")
        be:sd("HITLANDMODEL", "hitmovepass01z02", 0, "OFFHIT")
        -- No script of this stage asks for flag 493; what it stands for is not known.
        be:FLGset(493, 1)
        be:FLGset(46, 0)
    end
    -- Flag 47: the lever starts a lift. No script of this stage sets it.
    if be:FLGisOn(47) == 1 then
        be:sd("MODELCTRL", "g_lift02z02", 0, "SQ_SWON")
        be:sd("HITLANDMODEL", "hitlift020", 0, "OFFHIT")
        be:FLGset(47, 0)
    end
    -- Flag 48, set by the start script: the case that happens here. The passage moves and its invisible wall lets
    -- players through.
    if be:FLGisOn(48) == 1 then
        be:sd("MODELCTRL", "g_movepass02z02", 0, "SQ_SWON")
        be:sd("HITLANDMODEL", "hitmovepass02z02", 0, "OFFHIT")
        be:FLGset(48, 0)
    end
end
