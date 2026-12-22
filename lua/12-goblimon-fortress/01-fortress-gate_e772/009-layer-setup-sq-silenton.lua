-- start.lua
-- Prepares the stage once its files are loaded: places the players, four breaking gates and the trap box, starts
-- music and ambient sound. Gates 0, 2 and 3 start open and passable; gate 1 stays shut.
funcStartLayerSet()
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.9,0.9,0.9>/V<0.9,0.9,0.9>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.22,0.14,0.08>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
be:sd("MATCTRL", nil, -1, "PAUSE")
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
be:sd("MODELCTRL", "g_breakinggatez05", 0, "GENERATE", "V<-115,10,15>/V<0,90,0>")
be:sd("MODELCTRL", "g_breakinggatez05", 1, "GENERATE", "V<5,10,-105>/V<0,0,0>")
be:sd("MODELCTRL", "g_breakinggatez05", 2, "GENERATE", "V<125,10,15>/V<0,-90,0>")
be:sd("MODELCTRL", "g_breakinggatez05", 3, "GENERATE", "V<5,10,135>/V<0,180,0>")
be:sd("MODELCTRL", "g_trapboxz05", 0, "GENERATE", "V<35,10,155>/V<0,0,0>")
be:sd("MODELCTRL", "g_breakinggatez05", 0, "SQ_SILENTON")
be:sd("MODELCTRL", "g_breakinggatez05", 2, "SQ_SILENTON")
be:sd("MODELCTRL", "g_breakinggatez05", 3, "SQ_SILENTON")
be:sd("HITLANDMODEL", "hitbreakinggatez050", 0, "OFFHIT")
be:sd("HITLANDMODEL", "hitbreakinggatez052", 0, "OFFHIT")
be:sd("HITLANDMODEL", "hitbreakinggatez053", 0, "OFFHIT")
be:sd("SOUND", nil, -1, "PLAY", "ST_GOBLI")
be:sd("SOUND", nil, -1, "PLAY", "AM_GOBLI")
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
