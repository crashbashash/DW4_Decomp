-- startnpc.lua
-- Places the stage's two recorders, which the players can talk to; the scene started during the stage's setup runs
-- it.
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 0, "GENERATE", "SQ_SETDLF/V<45,54.999,305>/V<0,0,0>")
end
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 1, "GENERATE", "SQ_SETDLF/V<66.217,119.988,-250.105>/V<0,45,0>")
end
