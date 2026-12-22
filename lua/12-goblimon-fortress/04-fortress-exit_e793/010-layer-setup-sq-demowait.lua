-- start.lua
-- Prepares the stage once its files are loaded: sets the light, puts the players in, starts music and ambient sound,
-- and places the two breaking gates already open, with their invisible walls passable.
funcStartLayerSet()
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.9,0.9,0.9>/V<0.9,0.9,0.9>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.22,0.14,0.08>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
be:sd("MATCTRL", nil, -1, "PAUSE")
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
be:sd("MODELCTRL", "g_breakinggatez05", 0, "GENERATE", "V<5,10,-115>/V<0,0,0>")
be:sd("MODELCTRL", "g_breakinggatez05", 1, "GENERATE", "V<5,10,125>/V<0,0,0>")
be:sd("MODELCTRL", "g_breakinggatez05", 0, "SQ_SILENTON")
be:sd("MODELCTRL", "g_breakinggatez05", 1, "SQ_SILENTON")
be:sd("HITLANDMODEL", "hitbreakinggatez050", 0, "OFFHIT")
be:sd("HITLANDMODEL", "hitbreakinggatez051", 0, "OFFHIT")
be:sd("SOUND", nil, -1, "PLAY", "ST_GOBLI")
be:sd("SOUND", nil, -1, "PLAY", "AM_GOBLI")
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
