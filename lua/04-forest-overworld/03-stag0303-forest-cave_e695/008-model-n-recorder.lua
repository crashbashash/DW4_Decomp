-- startnpc.lua
-- Places the two recorders of the forest cave, which players can hit to read their messages. The stage's start script
-- runs it through a scene.
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 0, "GENERATE", "SQ_SETREO/V<567.007,60,-240>/V<0,45,0>")
end
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 1, "GENERATE", "SQ_SETDLF/V<290,10,-185>/V<0,0,0>")
end
