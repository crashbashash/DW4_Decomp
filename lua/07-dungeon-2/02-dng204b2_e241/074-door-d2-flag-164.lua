-- hit_g_dwbutton1.lua
-- When one of the five g_dwbutton1 switches is hit for the first time, turns it on: 0 and 1 open doors 0 and 1, 2 and
-- 3 together open door 10, and 4 starts enemy group 11. Flags 164 to 168 record the switches used.
be:MDLsetDMGTurn(0)
local shootRamNo = be:BLTgetShootRamNo()
local playerName = be:SYSgetPlayerName(shootRamNo)
if be:MDLgetRamNo() == 0 and be:FLGisOn(164) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:sd("MODELCTRL", "g_d2door", 0, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT", 45)
    be:FLGset(164, 1)
elseif be:MDLgetRamNo() == 1 and be:FLGisOn(165) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:sd("MODELCTRL", "g_d2door", 1, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT", 45)
    be:FLGset(165, 1)
elseif be:MDLgetRamNo() == 2 and be:FLGisOn(166) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    if be:FLGisOn(167) == 1 then
        be:sd("MODELCTRL", "g_d2door", 10, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
    end
    be:FLGset(166, 1)
elseif be:MDLgetRamNo() == 3 and be:FLGisOn(167) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    if be:FLGisOn(166) == 1 then
        be:sd("MODELCTRL", "g_d2door", 10, "SQ_SWON", 30)
        be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT", 45)
    end
    be:FLGset(167, 1)
elseif be:MDLgetRamNo() == 4 and be:FLGisOn(168) == 0 then
    be:sd("MODELCTRL", playerName, shootRamNo, "SQ_WAIT", 0)
    be:MDLsetSeq("SQ_SWON")
    be:sd("GENERATER", nil, -1, "START", "GENE-11")
    be:FLGset(168, 1)
end
