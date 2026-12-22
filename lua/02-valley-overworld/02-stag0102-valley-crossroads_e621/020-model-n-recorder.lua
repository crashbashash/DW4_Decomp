-- startnpc.lua
-- Places the stage's two recorders, the objects that players hit to get a message; each copy has its own talk script.
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 0, "GENERATE", "SQ_SETREO/V<370,57.999,105>/V<0,0,0>")
end
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 1, "GENERATE", "SQ_SETDLF/V<146.866,54,-490>/V<0,135,0>")
end
