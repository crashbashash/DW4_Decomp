-- hit_g_dbutton1.lua
-- When one of the four buttons is hit, switches off its energy barrier and makes the invisible wall there passable;
-- buttons 2 and 3 also open doors 1 and 0. Sets flag 144, 145, 146 or 147 for buttons 0 to 3, which records that the
-- button was used.
be:MDLsetDMGTurn(0)
if be:MDLgetRamNo() == 0 then
    be:sd("MODELCTRL", "g_dbarrierw2", 1, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw3", 1, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw4", 1, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 4, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 5, "SQ_POWEROF", 30)
    be:sd("HITLANDMODEL", "barrierwall03", 0, "OFFHIT", 30)
    be:FLGset(144, 1)
elseif be:MDLgetRamNo() == 1 then
    be:sd("MODELCTRL", "g_dbarrierw2", 0, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw3", 0, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw4", 0, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 2, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 3, "SQ_POWEROF", 30)
    be:sd("HITLANDMODEL", "barrierwall02", 0, "OFFHIT", 30)
    be:FLGset(145, 1)
elseif be:MDLgetRamNo() == 2 then
    be:sd("MODELCTRL", "g_dbarrierw1", 1, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw2", 3, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw3", 3, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 10, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 11, "SQ_POWEROF", 30)
    be:sd("HITLANDMODEL", "barrierwall06", 0, "OFFHIT", 30)
    be:sd("MODELCTRL", "g_dtdoor", 1, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
    be:FLGset(146, 1)
elseif be:MDLgetRamNo() == 3 then
    be:sd("MODELCTRL", "g_dbarrierw1", 0, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw2", 2, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierw3", 2, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 8, "SQ_POWEROF", 30)
    be:sd("MODELCTRL", "g_dbarrierp", 9, "SQ_POWEROF", 30)
    be:sd("HITLANDMODEL", "barrierwall05", 0, "OFFHIT", 30)
    be:sd("MODELCTRL", "g_dtdoor", 0, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
    be:FLGset(147, 1)
end
