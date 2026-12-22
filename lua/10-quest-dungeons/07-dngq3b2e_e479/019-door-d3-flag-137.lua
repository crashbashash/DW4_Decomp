-- hit_g_dwbutton1.lua
-- When a player hits the button g_dwbutton1, switches it on and opens door 11, which the right offering had shut on
-- the highest difficulty. Works once, only while flag 121 (right offering made) is on, and sets flag 137.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
if be:MDLgetRamNo() == 0 and be:FLGisOn(137) == 0 and be:FLGisOn(121) == 1 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:sd("MODELCTRL", "g_d3door", 11, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT", 45)
    be:FLGset(137, 1)
end
