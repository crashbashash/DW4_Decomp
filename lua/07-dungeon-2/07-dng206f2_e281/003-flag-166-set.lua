-- hit_g_dwbutton1.lua
-- Runs when one of the three g_dwbutton1 buttons is hit: the first hit switches it on, turns off its energy barrier
-- and makes the invisible wall there passable. Flag 166, 167 or 168, one per button, keeps that barrier off.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
if be:MDLgetRamNo() == 0 and be:FLGisOn(166) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:FLGset(166, 1)
    be:sd("MODELCTRL", "g_dbarrierw1", 1, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw2", 1, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw3", 1, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 2, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 3, "SQ_POWEROF", 30)
    be:sd("HITLANDMODEL", "barrierwall01", 0, "OFFHIT", 30)
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(167) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:FLGset(167, 1)
    be:sd("MODELCTRL", "g_dbarrierw1", 0, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw2", 0, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw3", 0, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 0, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 1, "SQ_POWEROF", 30)
    be:sd("HITLANDMODEL", "barrierwall02", 0, "OFFHIT", 30)
elseif be:MDLgetRamNo() == 2 and be:FLGisOn(168) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:FLGset(168, 1)
    be:sd("MODELCTRL", "g_dbarrierw1", 2, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw2", 2, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw3", 2, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 4, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 5, "SQ_POWEROF", 30)
    be:sd("HITLANDMODEL", "barrierwall03", 0, "OFFHIT", 30)
end
