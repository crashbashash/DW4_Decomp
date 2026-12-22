-- start.lua
-- Prepares Lucemon's arena once its files are loaded: sets the lights if the light mode asks for it, places the
-- players in their waiting pose for the opening scene, creates the helper model f_luce1 and the status displays, and
-- keeps the screen dark.
funcStartLayerSet()
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.8,0.8,0.8>/V<0.8,0.8,0.8>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.1,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
be:sd("MODELCTRL", "f_luce1", 0, "GENERATE", "V<0.0,10.0,0.0>/V<0.0,0.0,0.0>/SQ_WAIT")
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
