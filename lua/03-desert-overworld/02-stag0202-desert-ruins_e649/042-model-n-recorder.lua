-- startnpc.lua
-- Places the two recorders the players can talk to in the stage; run by the scene that the stage's setup starts.
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 0, "GENERATE", "SQ_SETDLF/V<-605,200,375>/V<0,90,0>")
end
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 1, "GENERATE", "SQ_SETREO/V<635,60,-375>/V<0,0,0>")
end
