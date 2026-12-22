-- hit_g_dwbutton1.lua
-- Runs when a wall button is hit. Button 0 switches on once, together with floor button 7, opens door 13 and removes
-- the invisible wall in it; flag 244 records this so that it does not happen again.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
if be:MDLgetRamNo() == 0 and be:FLGisOn(244) ~= 1 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:FLGset(244, 1)
    be:sd("MODELCTRL", "g_dbutton1", 7, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_d4door", 13, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT", 45)
end
