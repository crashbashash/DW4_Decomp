-- startnpc.lua
-- Places the three recorders (n_recorder) in the desert canyon; the stage's start script has it run in a scene.
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 0, "GENERATE", "SQ_SETREO/V<395,109.540,-155>/V<0,0,0>")
end
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 1, "GENERATE", "SQ_SETDLF/V<340,60,395>/V<0,0,0>")
end
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 2, "GENERATE", "SQ_SETDLF/V<115,110,-155>/V<0,0,0>")
end
