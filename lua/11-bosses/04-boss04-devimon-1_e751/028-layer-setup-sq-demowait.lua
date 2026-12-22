-- start.lua
-- Runs when the files of the Devimon boss stage are loaded: sets the light, puts the players in and lets them wait
-- for the entry scene, creates the f_devl1e model in the middle, darkens the screen and creates the players' status
-- displays.
funcStartLayerSet()
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.8,0.8,0.8>/V<0.8,0.8,0.8>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.1,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
be:sd("MODELCTRL", "f_devl1e", 0, "GENERATE", "V<0.0,10.0,0.0>/V<0.0,0.0,0.0>/SQ_WALK")
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
