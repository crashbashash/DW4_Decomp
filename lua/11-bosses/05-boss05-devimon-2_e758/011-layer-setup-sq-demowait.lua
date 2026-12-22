-- start.lua
-- Prepares the Devimon boss stage once its files are loaded: sets the lights, puts the players in, waiting for the
-- opening scene, and places the models f_devl25 (two copies) and f_devl26, the dark screen and the players' status
-- displays.
funcStartLayerSet()
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.8,0.8,0.8>/V<0.8,0.8,0.8>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.1,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
be:sd("MODELCTRL", "f_devl25", 0, "GENERATE", "V<0.0,30.0,0.0>/V<0.0,0.0,0.0>/SQ_WALK01")
be:sd("MODELCTRL", "f_devl25", 1, "GENERATE", "V<0.0,30.0,0.0>/V<0.0,180.0,0.0>/SQ_WALK01")
be:sd("MODELCTRL", "f_devl26", 0, "GENERATE", "V<0,10,0>/V<0,0,0>/SQ_WAIT01")
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
