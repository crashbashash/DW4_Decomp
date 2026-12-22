-- hit_g_dwbutton1.lua
-- Runs when one of the two barrier buttons is hit: the first time, it switches on, turns off its barrier and makes
-- the invisible wall there passable. Button 0 sets flag 186 and button 1 flag 187, which keep the barriers off on
-- later visits.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
if be:MDLgetRamNo() == 0 and be:FLGisOn(186) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:FLGset(186, 1)
    be:sd("MODELCTRL", "g_dbarrierw2", 1, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw3", 1, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 2, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 3, "SQ_POWEROF", 30)
    be:sd("HITLANDMODEL", "barrierwall02", 0, "OFFHIT", 30)
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(187) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:FLGset(187, 1)
    be:sd("MODELCTRL", "g_dbarrierw2", 0, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw3", 0, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 0, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 1, "SQ_POWEROF", 30)
    be:sd("HITLANDMODEL", "barrierwall01", 0, "OFFHIT", 30)
end
