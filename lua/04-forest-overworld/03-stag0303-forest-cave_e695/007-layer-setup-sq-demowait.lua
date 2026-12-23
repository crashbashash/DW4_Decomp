-- start.lua
-- Sets up the forest cave once its files are loaded: lights, players, 13 damaging fog clouds, 20 flowers and the
-- background sounds. Also sets flag 0, which no script of this stage asks for, and has a scene place the two
-- recorders. The picture stays dark until first.lua brings the players in and fades in.
funcStartLayerSet()
-- Only when the light mode in the options is not 0: two lights of the stage get other colours. What each of the three
-- values of a light stands for is not known.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,0.7,1.0>/V<1.0,0.7,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.15,0.23,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
-- Stops all areas on the ground, here the two exits, while the stage is being set up.
be:sd("MATCTRL", nil, -1, "PAUSE")
funcPlayerSet()
-- All players play the waiting sequence for scenes: once now and once more a frame later. Why it is sent twice is not
-- known.
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
-- 13 clouds of damaging fog, spaced 200 apart over the cave. Each line gives the copy's number, its place and its
-- direction.
be:sd("MODELCTRL", "g_damagefogz06", 0, "GENERATE", "V<-408,23.75,70>/V<0,0,0>")
be:sd("MODELCTRL", "g_damagefogz06", 1, "GENERATE", "V<-408,23.75,270>/V<0,0,0>")
be:sd("MODELCTRL", "g_damagefogz06", 2, "GENERATE", "V<-208,23.75,-30>/V<0,0,0>")
be:sd("MODELCTRL", "g_damagefogz06", 3, "GENERATE", "V<-208,23.75,170>/V<0,0,0>")
be:sd("MODELCTRL", "g_damagefogz06", 4, "GENERATE", "V<-8,23.75,-130>/V<0,0,0>")
be:sd("MODELCTRL", "g_damagefogz06", 5, "GENERATE", "V<-8,23.75,70>/V<0,0,0>")
be:sd("MODELCTRL", "g_damagefogz06", 6, "GENERATE", "V<-8,23.75,270>/V<0,0,0>")
be:sd("MODELCTRL", "g_damagefogz06", 7, "GENERATE", "V<192,23.75,-130>/V<0,0,0>")
be:sd("MODELCTRL", "g_damagefogz06", 8, "GENERATE", "V<192,23.75,70>/V<0,0,0>")
be:sd("MODELCTRL", "g_damagefogz06", 9, "GENERATE", "V<192,23.75,270>/V<0,0,0>")
be:sd("MODELCTRL", "g_damagefogz06", 10, "GENERATE", "V<392,23.75,-130>/V<0,0,0>")
be:sd("MODELCTRL", "g_damagefogz06", 11, "GENERATE", "V<392,23.75,70>/V<0,0,0>")
be:sd("MODELCTRL", "g_damagefogz06", 12, "GENERATE", "V<592,23.75,-130>/V<0,0,0>")
-- 20 flowers. The last number, where there is one, is a delay of 20 to 120 frames (up to 2 seconds), so they do not
-- all appear at once. What the flowers do to players is not shown here.
be:sd("MODELCTRL", "g_pflowerz06", 0, "GENERATE", "V<-125,25,135>/V<0,0,0>")
be:sd("MODELCTRL", "g_pflowerz06", 1, "GENERATE", "V<-95,25,15>/V<0,14.610,0>", 40)
be:sd("MODELCTRL", "g_pflowerz06", 2, "GENERATE", "V<-60,25,50>/V<0,0,0>", 20)
be:sd("MODELCTRL", "g_pflowerz06", 3, "GENERATE", "V<-45,25,55>/V<0,84.937,0>", 80)
be:sd("MODELCTRL", "g_pflowerz06", 4, "GENERATE", "V<5,25,-55>/V<0,0,0>")
be:sd("MODELCTRL", "g_pflowerz06", 5, "GENERATE", "V<15,25,-45>/V<0,0,0>", 120)
be:sd("MODELCTRL", "g_pflowerz06", 6, "GENERATE", "V<60,25,-10>/V<0,84.937,0>", 20)
be:sd("MODELCTRL", "g_pflowerz06", 7, "GENERATE", "V<65,25,85>/V<0,0,0>", 40)
be:sd("MODELCTRL", "g_pflowerz06", 8, "GENERATE", "V<75,25,75>/V<0,0,0>")
be:sd("MODELCTRL", "g_pflowerz06", 9, "GENERATE", "V<-30,25,160>/V<0,70.326,0>", 80)
be:sd("MODELCTRL", "g_pflowerz06", 10, "GENERATE", "V<35,25,165>/V<0,14.610,0>", 20)
be:sd("MODELCTRL", "g_pflowerz06", 11, "GENERATE", "V<55,25,185>/V<0,0,0>", 120)
be:sd("MODELCTRL", "g_pflowerz06", 12, "GENERATE", "V<190,25,90>/V<0,70.326,0>")
be:sd("MODELCTRL", "g_pflowerz06", 13, "GENERATE", "V<165,25,-25>/V<0,0,0>", 20)
be:sd("MODELCTRL", "g_pflowerz06", 14, "GENERATE", "V<205,25,-25>/V<0,0,0>", 40)
be:sd("MODELCTRL", "g_pflowerz06", 15, "GENERATE", "V<300,25,-100>/V<0,111.196,0>")
be:sd("MODELCTRL", "g_pflowerz06", 16, "GENERATE", "V<310,25,-80>/V<0,26.259,0>", 80)
be:sd("MODELCTRL", "g_pflowerz06", 17, "GENERATE", "V<345,25,-105>/V<0,40.869,0>", 20)
be:sd("MODELCTRL", "g_pflowerz06", 18, "GENERATE", "V<310,25,10>/V<0,26.259,0>", 120)
be:sd("MODELCTRL", "g_pflowerz06", 19, "GENERATE", "V<300,25,50>/V<0,40.869,0>")
-- Flag 0 is a story flag kept beyond this stage. Its exact meaning is not known; no script of this stage asks for it.
be:FLGset(0, 1)
-- A scene runs the script that places the two recorders, which players hit to read their messages.
be:DMsetLua("startnpc.lua")
be:DMrun()
-- Two sounds for the stage: by their names ST_ is the music and AM_ the surrounding forest noise.
be:sd("SOUND", nil, -1, "PLAY", "ST_VENOM")
be:sd("SOUND", nil, -1, "PLAY", "AM_FORR2")
-- The model that covers the picture starts in black at once (0 frames), so nothing is seen until first.lua fades in.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
