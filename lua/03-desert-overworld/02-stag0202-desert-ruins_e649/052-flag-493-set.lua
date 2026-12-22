-- hit_g_lever01z02.lua
-- When a player hits the lever, switches it on along with what is waiting for it: moving passage 1 (flag 46, then
-- sets flag 493), lift 02 (flag 47, turned on at the stage's setup) or moving passage 2 (flag 48), and removes the
-- invisible wall there.
be:MDLsetDMGTurn(0)
if be:MDLgetHp() > 0 then
    local shootRamNo = be:BLTgetShootRamNo()
    local playerName = be:SYSgetPlayerName(shootRamNo)
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:MDLaddHp(-100)
    if be:FLGisOn(46) == 1 then
        be:sd("MODELCTRL", "g_movepass01z02", 0, "SQ_SWON")
        be:sd("HITLANDMODEL", "hitmovepass01z02", 0, "OFFHIT")
        be:FLGset(493, 1)
        be:FLGset(46, 0)
    end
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
