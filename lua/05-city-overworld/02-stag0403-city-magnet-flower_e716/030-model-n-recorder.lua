-- startnpc.lua
-- Places the stage's two recorders, which players can talk to, at their fixed spots. The scene started by the stage's
-- setup script runs it, and no condition or story flag is checked.
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 0, "GENERATE", "SQ_SETREO/V<-125,90,-165>/V<0,0,0>")
end
if 1 == 1 then
    be:sd("MODELCTRL", "n_recorder", 1, "GENERATE", "SQ_SETREO/V<455,10,175>/V<0,-90,0>")
end
