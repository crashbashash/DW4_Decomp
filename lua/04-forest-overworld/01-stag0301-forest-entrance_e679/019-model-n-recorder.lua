-- startnpc.lua
-- Puts the two recorders that the players can talk to into the stage, each at its fixed place. The start script has
-- it run in a scene while the stage is being set up.
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 0, "GENERATE", "SQ_SETDLF/V<-505,120,-55>/V<0,90,0>")
end
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 1, "GENERATE", "SQ_SETREO/V<-50,110,-123.465>/V<0,-45,0>")
end
