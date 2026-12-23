-- hit_g_lever01z02.lua
-- Runs when a player hits the lever, which works only once. It switches on whatever is waiting for it and opens the
-- invisible wall there: moving passage 1 (flag 46), lift 02 (flag 47) or moving passage 2 (flag 48). The stage's
-- setup sets flag 47; no script of this stage sets 46 or 48. Passage 1 also sets flag 493, which no script of this
-- stage asks for.
be:MDLsetDMGTurn(0)
-- The lever still has HP, so it has not been used yet.
if be:MDLgetHp() > 0 then
    local shootRamNo = be:BLTgetShootRamNo()
    local playerName = be:SYSgetPlayerName(shootRamNo)
    -- The player who hit it goes back to standing.
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    -- Uses up the lever's HP, so that further hits do nothing.
    be:MDLaddHp(-100)
    -- Flag 46: moving passage 1 waits for the lever. Each of the three flags is cleared once its device runs.
    if be:FLGisOn(46) == 1 then
        be:sd("MODELCTRL", "g_movepass01z02", 0, "SQ_SWON")
        be:sd("HITLANDMODEL", "hitmovepass01z02", 0, "OFFHIT")
        be:FLGset(493, 1)
        be:FLGset(46, 0)
    end
    -- Flag 47: lift 02 waits for the lever.
    if be:FLGisOn(47) == 1 then
        be:sd("MODELCTRL", "g_lift02z02", 0, "SQ_SWON")
        be:sd("HITLANDMODEL", "hitlift020", 0, "OFFHIT")
        be:FLGset(47, 0)
    end
    -- Flag 48: moving passage 2 waits for the lever.
    if be:FLGisOn(48) == 1 then
        be:sd("MODELCTRL", "g_movepass02z02", 0, "SQ_SWON")
        be:sd("HITLANDMODEL", "hitmovepass02z02", 0, "OFFHIT")
        be:FLGset(48, 0)
    end
end
