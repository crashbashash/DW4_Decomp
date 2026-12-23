-- start.lua
-- Prepares the Devimon boss stage once its files are loaded: sets the lights, puts the players in, waiting for the
-- opening scene, and places the models f_devl25 (two copies) and f_devl26, the dark screen and the players' status
-- displays. first.lua then opens the fight.
funcStartLayerSet()
-- Only when the light mode in the options is not 0: one light gets a grey-white colour, the other a faint violet one.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.8,0.8,0.8>/V<0.8,0.8,0.8>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.1,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
-- The players stand waiting for the opening scene. The same message goes out again one frame later; why is not known.
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
-- Two copies of f_devl25 at the middle of the arena, facing opposite ways. What they look like and what they are for
-- is not known.
be:sd("MODELCTRL", "f_devl25", 0, "GENERATE", "V<0.0,30.0,0.0>/V<0.0,0.0,0.0>/SQ_WALK01")
be:sd("MODELCTRL", "f_devl25", 1, "GENERATE", "V<0.0,30.0,0.0>/V<0.0,180.0,0.0>/SQ_WALK01")
-- de8_f_devl21.lua later changes the scale of f_devl26 in two steps and then makes it leave. What it looks like is
-- not known.
be:sd("MODELCTRL", "f_devl26", 0, "GENERATE", "V<0,10,0>/V<0,0,0>/SQ_WAIT01")
-- The screen is dark from the first frame.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
