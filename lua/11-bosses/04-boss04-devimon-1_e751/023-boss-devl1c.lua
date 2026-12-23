-- cal_f_devl1.lua
-- Called by Devimon's sequence SQ_MAGIC, with which he summons helpers: makes the f_devl1c model appear above a
-- random one of four places in the arena and restarts three enemy groups, 5, 7 and 9 or 6, 8 and 10, depending on the
-- warp position he last took. Three is noted as the number of e_mecha4bs enemies still in play. What f_devl1c looks
-- like is not known.

-- Which of the four places. The e_mecha4bs enemies later walk to it, and it decides which group follows when one of
-- them evolves.
g_UFOPos = be:SYSgetRandom(4)
-- One mark for each e_mecha4bs copy, 0 for each new summoning. p2w_f_devl1c.lua leaves a marked copy out when the
-- others play SQ_EXTEND; who sets the marks to 1 is not shown here.
if not g_DmgChk0 then
    g_DmgChk0 = 0
end
if not g_DmgChk1 then
    g_DmgChk1 = 0
end
if not g_DmgChk2 then
    g_DmgChk2 = 0
end
if g_UFOPos == 0 then
    be:sd("MODELCTRL", "f_devl1c", 0, "GENERATE", "V<40.0,50.0,-40.0>/V<0.0,0.0,0.0>/SQ_ENTR")
elseif g_UFOPos == 1 then
    be:sd("MODELCTRL", "f_devl1c", 0, "GENERATE", "V<40.0,50.0,40.0>/V<0.0,0.0,0.0>/SQ_ENTR")
elseif g_UFOPos == 2 then
    be:sd("MODELCTRL", "f_devl1c", 0, "GENERATE", "V<-40.0,50.0,40.0>/V<0.0,0.0,0.0>/SQ_ENTR")
elseif g_UFOPos == 3 then
    be:sd("MODELCTRL", "f_devl1c", 0, "GENERATE", "V<-40.0,50.0,-40.0>/V<0.0,0.0,0.0>/SQ_ENTR")
end
-- Number of e_mecha4bs still in play; goes down by one each time one evolves into an f_devl1b.
g_mecha4live = 3
g_DmgChk0 = 0
g_DmgChk1 = 0
g_DmgChk2 = 0
-- Devimon's place among the six warp positions at the arena's edge: even numbers use one set of groups, the others
-- the second set. How the two sets differ is not known.
if g_f_devl1Pos == 0 or g_f_devl1Pos == 2 or g_f_devl1Pos == 4 then
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-05")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-07")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-09")
else
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-06")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-08")
    be:sd("GENERATER", nil, -1, "RESTART", "GENE-10")
end
