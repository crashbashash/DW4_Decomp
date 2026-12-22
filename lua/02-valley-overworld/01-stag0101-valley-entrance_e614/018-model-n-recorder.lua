-- startnpc.lua
-- Places the three recorders of the stage, whose messages the players can read; the stage's start script has it run
-- in a scene.
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 0, "GENERATE", "SQ_SETREO/V<-380,57.999,-215>/V<0,0,0>")
end
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 1, "GENERATE", "SQ_SETREO/V<482.542,50,130>/V<0,-45,0>")
end
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 2, "GENERATE", "SQ_SETDLF/V<195,66,-302>/V<0,180,0>")
end
