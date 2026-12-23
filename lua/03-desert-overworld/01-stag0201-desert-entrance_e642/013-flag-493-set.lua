-- hit_g_lever01z02.lua
-- Runs when the lever is hit and switches it on, once. While flag 46 is on, it also sets the moving passage going,
-- opens its invisible wall and sets flag 493, by which start.lua shows both as already on at later visits. Flags 47
-- and 48 would do the same for a lift and a second passage, but no script of this stage sets them.
be:MDLsetDMGTurn(0)
-- The lever's HP serve as its switch: with none left, further hits do nothing.
if be:MDLgetHp() > 0 then
    local shootRamNo = be:BLTgetShootRamNo()
    local playerName = be:SYSgetPlayerName(shootRamNo)
    -- The player who hit it goes back to standing.
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:MDLaddHp(-100)
    -- Flag 46: the lever is to work the first passage. start.lua sets it, and it is cleared here once used.
    if be:FLGisOn(46) == 1 then
        be:sd("MODELCTRL", "g_movepass01z02", 0, "SQ_SWON")
        be:sd("HITLANDMODEL", "hitmovepass01z02", 0, "OFFHIT")
        -- Flag 493: the passage is open for good. start.lua asks for it.
        be:FLGset(493, 1)
        be:FLGset(46, 0)
    end
    -- Flag 47 stands for a lift, flag 48 below for a second passage. Neither leaves a lasting flag behind.
    if be:FLGisOn(47) == 1 then
        be:sd("MODELCTRL", "g_lift02z02", 0, "SQ_SWON")
        be:sd("HITLANDMODEL", "hitlift020", 0, "OFFHIT")
        be:FLGset(47, 0)
    end
    if be:FLGisOn(48) == 1 then
        be:sd("MODELCTRL", "g_movepass02z02", 0, "SQ_SWON")
        be:sd("HITLANDMODEL", "hitmovepass02z02", 0, "OFFHIT")
        be:FLGset(48, 0)
    end
end
