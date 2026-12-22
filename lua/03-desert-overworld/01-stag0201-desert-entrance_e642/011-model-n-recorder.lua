-- startnpc.lua
-- Places the stage's two recorders, which players can talk to. The stage's start script runs it in a scene.
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 0, "GENERATE", "SQ_SETREO/V<-240,250,-200>/V<0,0,0>")
end
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 1, "GENERATE", "SQ_SETREO/V<105,200,395>/V<0,180,0>")
end
