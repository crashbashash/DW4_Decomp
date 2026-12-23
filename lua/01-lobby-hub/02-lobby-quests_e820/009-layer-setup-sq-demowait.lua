-- start.lua
-- Sets up the lobby once its files are loaded: players, light, gates, music and displays. It works out anew the flags
-- from 908 to 936 (level, forms, cards, difficulty, number of players), which say who may take a quest, and places
-- the persons who belong to the current story chapter: Digi-Elves, quest givers, Leomon and Agumon.
funcStartLayerSet()
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.1,1.1,1.1>/V<1.1,1.1,1.1>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.2,0.35>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
-- The areas on the floor stay dead while the lobby is being set up.
be:sd("MATCTRL", nil, -1, "PAUSE")
funcPlayerSet()
-- Entrances 1, 2 and 4: the players stand waiting. At all others they are hidden at first. Where 1, 2 and 4 come from
-- is not known.
if be:PLAYERgetPos() == 1 then
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
elseif be:PLAYERgetPos() == 2 then
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
elseif be:PLAYERgetPos() == 4 then
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
else
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
end
-- No later chapter is on (2 Death Valley open, 3 its boss beaten, 4 Dry Land, 5 Venom Jungle, 6 Machine Pit, 86 story
-- cleared): so it is 1, the opening lessons.
if be:FLGisOn(2) == 0 and be:FLGisOn(3) == 0 and be:FLGisOn(4) == 0 and be:FLGisOn(5) == 0 and be:FLGisOn(6) == 0 and be:FLGisOn(86) == 0 then
    be:FLGset(1, 1)
else
end
-- The lobby's devices: g_cyexit the return gate, g_cyheal the healing place; the other two are switched by the
-- chapter and by flag 424 below.
be:sd("MODELCTRL", "g_cyexit", 0, "GENERATE", "V<155,57,55>/V<0,0,0>")
be:sd("MODELCTRL", "g_cyheal", 0, "GENERATE", "V<115,10,-95>/V<0,0,0>")
be:sd("MODELCTRL", "g_cytelep1", 0, "GENERATE", "V<5,27,-95>/V<0,0,0>")
be:sd("MODELCTRL", "g_cytrerp2", 0, "GENERATE", "V<5,27,15>/V<0,0,0>")
-- 70: the final boss is defeated. The chapter Machine Pit (6) ends and 86 (main story cleared) begins.
if be:FLGisOn(70) == 1 then
    be:FLGset(6, 0)
    be:FLGset(86, 1)
end
-- g_cytelep1 has no power during the lessons and in chapter 3, after Death Valley's boss is beaten.
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "g_cytelep1", 0, "SQ_POWEROF")
elseif be:FLGisOn(3) == 1 then
    be:sd("MODELCTRL", "g_cytelep1", 0, "SQ_POWEROF")
else
    be:sd("MODELCTRL", "g_cytelep1", 0, "SQ_POWERON")
end
if not be:SYSgetGateStageName() then
    be:SYSsetGateStage("GateOff", -1)
end
-- The return gate has power only if a stage is stored to go back to, no quest is in progress (409) and it is not
-- chapter 3.
if be:SYSgetGateStageName() ~= "GateOff" and be:FLGisOn(409) == 0 then
    if be:FLGisOn(3) == 1 then
        be:sd("MODELCTRL", "g_cyexit", 0, "SQ_POWEROF")
    else
        be:sd("MODELCTRL", "g_cyexit", 0, "SQ_POWERON")
    end
else
    be:sd("MODELCTRL", "g_cyexit", 0, "SQ_POWEROF")
end
-- 424: a quest is in progress. It also closes the exit to stagML02 (mate01.lua).
if be:FLGisOn(424) == 0 then
    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
elseif be:FLGisOn(424) == 1 then
    be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWEROF")
end
-- In chapter 3, after Death Valley's boss is beaten, the lobby has other background sound and hurried music.
if be:FLGisOn(3) == 0 then
    be:sd("SOUND", nil, -1, "PLAY", "AM_LOBBY")
elseif be:FLGisOn(3) == 1 then
    be:sd("SOUND", nil, -1, "PLAY", "AM_OFNI2")
end
if be:FLGisOn(3) == 0 then
    be:sd("SOUND", nil, -1, "PLAY", "ST_LOBBY")
elseif be:FLGisOn(3) == 1 then
    be:sd("SOUND", nil, -1, "PLAY", "QS_HURRY")
end
-- The screen starts dark.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
local local_0
g_joincount = 0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        g_joincount = g_joincount + 1
    end
end
-- Somebody playing alone gets copy 4 of the panel; otherwise each player gets the copy with his own number, side by
-- side.
if g_joincount == 1 then
    be:sd("MODELCTRL", "i_stpnl06", 4, "GENERATE")
else
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            if playerIndex == 0 then
                be:sd("MODELCTRL", "i_stpnl06", 0, "GENERATE", "V<-260,-160,0>")
            elseif playerIndex == 1 then
                be:sd("MODELCTRL", "i_stpnl06", 1, "GENERATE", "V<-110,-160,0>")
            elseif playerIndex == 2 then
                be:sd("MODELCTRL", "i_stpnl06", 2, "GENERATE", "V<40,-160,0>")
            elseif playerIndex == 3 then
                be:sd("MODELCTRL", "i_stpnl06", 3, "GENERATE", "V<190,-160,0>")
            end
        end
    end
end
-- 908, 909, 910: player 1 has reached level 16, 46, 76. That is asked for the quest Barbarian Cave on normal, hard,
-- very hard.
be:FLGset(908, 0)
if be:SYSgetPlayerLevel(0) >= 16 then
    be:FLGset(908, 1)
end
be:FLGset(909, 0)
if be:SYSgetPlayerLevel(0) >= 46 then
    be:FLGset(909, 1)
end
be:FLGset(910, 0)
if be:SYSgetPlayerLevel(0) >= 76 then
    be:FLGset(910, 1)
end
-- 922, 923, 924: player 1 has at least 2, 5, 8 of the 16 Digimon forms. That is asked for the quest Undead Yard, by
-- difficulty.
be:FLGset(922, 0)
if be:SYSisGetShinkaDigimon(0, 0) + be:SYSisGetShinkaDigimon(0, 1) + be:SYSisGetShinkaDigimon(0, 2) + be:SYSisGetShinkaDigimon(0, 3) + be:SYSisGetShinkaDigimon(0, 4) + be:SYSisGetShinkaDigimon(0, 5) + be:SYSisGetShinkaDigimon(0, 6) + be:SYSisGetShinkaDigimon(0, 7) + be:SYSisGetShinkaDigimon(0, 8) + be:SYSisGetShinkaDigimon(0, 9) + be:SYSisGetShinkaDigimon(0, 10) + be:SYSisGetShinkaDigimon(0, 11) + be:SYSisGetShinkaDigimon(0, 12) + be:SYSisGetShinkaDigimon(0, 13) + be:SYSisGetShinkaDigimon(0, 14) + be:SYSisGetShinkaDigimon(0, 15) >= 2 then
    be:FLGset(922, 1)
end
be:FLGset(923, 0)
if be:SYSisGetShinkaDigimon(0, 0) + be:SYSisGetShinkaDigimon(0, 1) + be:SYSisGetShinkaDigimon(0, 2) + be:SYSisGetShinkaDigimon(0, 3) + be:SYSisGetShinkaDigimon(0, 4) + be:SYSisGetShinkaDigimon(0, 5) + be:SYSisGetShinkaDigimon(0, 6) + be:SYSisGetShinkaDigimon(0, 7) + be:SYSisGetShinkaDigimon(0, 8) + be:SYSisGetShinkaDigimon(0, 9) + be:SYSisGetShinkaDigimon(0, 10) + be:SYSisGetShinkaDigimon(0, 11) + be:SYSisGetShinkaDigimon(0, 12) + be:SYSisGetShinkaDigimon(0, 13) + be:SYSisGetShinkaDigimon(0, 14) + be:SYSisGetShinkaDigimon(0, 15) >= 5 then
    be:FLGset(923, 1)
end
be:FLGset(924, 0)
if be:SYSisGetShinkaDigimon(0, 0) + be:SYSisGetShinkaDigimon(0, 1) + be:SYSisGetShinkaDigimon(0, 2) + be:SYSisGetShinkaDigimon(0, 3) + be:SYSisGetShinkaDigimon(0, 4) + be:SYSisGetShinkaDigimon(0, 5) + be:SYSisGetShinkaDigimon(0, 6) + be:SYSisGetShinkaDigimon(0, 7) + be:SYSisGetShinkaDigimon(0, 8) + be:SYSisGetShinkaDigimon(0, 9) + be:SYSisGetShinkaDigimon(0, 10) + be:SYSisGetShinkaDigimon(0, 11) + be:SYSisGetShinkaDigimon(0, 12) + be:SYSisGetShinkaDigimon(0, 13) + be:SYSisGetShinkaDigimon(0, 14) + be:SYSisGetShinkaDigimon(0, 15) >= 8 then
    be:FLGset(924, 1)
end
-- 925, 926, 927: player 1 has at least 25, 35, 45 cards. That is asked for the quest Captive Dungeon, by difficulty.
be:FLGset(925, 0)
if be:SYSctlCardFolder("KAZU", 0) >= 25 then
    be:FLGset(925, 1)
end
be:FLGset(926, 0)
if be:SYSctlCardFolder("KAZU", 0) >= 35 then
    be:FLGset(926, 1)
end
be:FLGset(927, 0)
if be:SYSctlCardFolder("KAZU", 0) >= 45 then
    be:FLGset(927, 1)
end
-- 928, 929, 930: all seven quests are done on normal, hard, very hard. No script of this stage asks for them.
if be:FLGisOn(426) == 1 and be:FLGisOn(427) == 1 and be:FLGisOn(428) == 1 and be:FLGisOn(429) == 1 and be:FLGisOn(430) == 1 and be:FLGisOn(431) == 1 and be:FLGisOn(432) == 1 then
    be:FLGset(928, 1)
else
    be:FLGset(928, 0)
end
if be:FLGisOn(433) == 1 and be:FLGisOn(434) == 1 and be:FLGisOn(435) == 1 and be:FLGisOn(436) == 1 and be:FLGisOn(437) == 1 and be:FLGisOn(438) == 1 and be:FLGisOn(439) == 1 then
    be:FLGset(929, 1)
else
    be:FLGset(929, 0)
end
if be:FLGisOn(440) == 1 and be:FLGisOn(441) == 1 and be:FLGisOn(442) == 1 and be:FLGisOn(443) == 1 and be:FLGisOn(444) == 1 and be:FLGisOn(445) == 1 and be:FLGisOn(446) == 1 then
    be:FLGset(930, 1)
else
    be:FLGset(930, 0)
end
-- 931, 932, 933: the difficulty is normal, hard, very hard.
be:FLGset(931, 0)
be:FLGset(932, 0)
be:FLGset(933, 0)
if be:SYSgetDifficulty() == 2 then
    be:FLGset(933, 1)
elseif be:SYSgetDifficulty() == 1 then
    be:FLGset(932, 1)
else
    be:FLGset(931, 1)
end
-- 935: one player only, asked for the quest Forbidden Shrine. 936: at most two players, asked for Captive Dungeon.
be:FLGset(935, 0)
if be:SYSgetPlayerNinzu() == 1 then
    be:FLGset(935, 1)
end
be:FLGset(936, 0)
if be:SYSgetPlayerNinzu() <= 2 then
    be:FLGset(936, 1)
end
-- 912 to 920: how far the sum in the junk shop (counter 1) has come, in nine steps; only the highest one reached is
-- on. No script of this stage asks for them.
be:FLGset(912, 0)
be:FLGset(913, 0)
be:FLGset(914, 0)
be:FLGset(915, 0)
be:FLGset(916, 0)
be:FLGset(917, 0)
be:FLGset(918, 0)
be:FLGset(919, 0)
be:FLGset(920, 0)
if be:COUNTERget(1) >= 3956000 then
    be:FLGset(920, 1)
elseif be:COUNTERget(1) >= 1956000 then
    be:FLGset(919, 1)
elseif be:COUNTERget(1) >= 956000 then
    be:FLGset(918, 1)
elseif be:COUNTERget(1) >= 456000 then
    be:FLGset(917, 1)
elseif be:COUNTERget(1) >= 206000 then
    be:FLGset(916, 1)
elseif be:COUNTERget(1) >= 86000 then
    be:FLGset(915, 1)
elseif be:COUNTERget(1) >= 26000 then
    be:FLGset(914, 1)
elseif be:COUNTERget(1) >= 6000 then
    be:FLGset(913, 1)
elseif be:COUNTERget(1) >= 1000 then
    be:FLGset(912, 1)
else
end
-- Digi-Elf n_digilfm 0 stands in the same place in every chapter.
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 0, "GENERATE", "V<258.187,40,174>/V<0,180,0>")
elseif be:FLGisOn(2) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 0, "GENERATE", "V<258.187,40,174>/V<0,180,0>")
elseif be:FLGisOn(3) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 0, "GENERATE", "V<258.187,40,174>/V<0,180,0>")
elseif be:FLGisOn(4) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 0, "GENERATE", "V<258.187,40,174>/V<0,180,0>")
elseif be:FLGisOn(5) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 0, "GENERATE", "V<258.187,40,174>/V<0,180,0>")
elseif be:FLGisOn(6) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 0, "GENERATE", "V<258.187,40,174>/V<0,180,0>")
elseif be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 0, "GENERATE", "V<258.187,40,174>/V<0,180,0>")
end
-- Quest giver of Barbarian Cave, there once flag 89 is on. All branches put him in the same place.
if be:FLGisOn(931) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(908) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<210,40,-90>/V<0,-90,0>")
-- 415 is set in his talk, 384 is the middle of his quest; the reward clears both. Only with both on and the level
-- reached is he missing, except in chapter 3.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(908) == 1 and be:FLGisOn(415) == 0 and be:FLGisOn(384) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<210,40,-90>/V<0,-90,0>")
elseif be:FLGisOn(931) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(908) == 1 and be:FLGisOn(415) == 1 and be:FLGisOn(384) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<210,40,-90>/V<0,-90,0>")
elseif be:FLGisOn(931) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(908) == 1 and be:FLGisOn(415) == 0 and be:FLGisOn(384) == 1 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<210,40,-90>/V<0,-90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(909) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<210,40,-90>/V<0,-90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(909) == 1 and be:FLGisOn(415) == 0 and be:FLGisOn(384) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<210,40,-90>/V<0,-90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(909) == 1 and be:FLGisOn(415) == 1 and be:FLGisOn(384) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<210,40,-90>/V<0,-90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(909) == 1 and be:FLGisOn(415) == 0 and be:FLGisOn(384) == 1 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<210,40,-90>/V<0,-90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(910) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<210,40,-90>/V<0,-90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(910) == 1 and be:FLGisOn(415) == 0 and be:FLGisOn(384) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<210,40,-90>/V<0,-90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(910) == 1 and be:FLGisOn(415) == 1 and be:FLGisOn(384) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<210,40,-90>/V<0,-90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(910) == 1 and be:FLGisOn(415) == 0 and be:FLGisOn(384) == 1 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<210,40,-90>/V<0,-90,0>")
-- In chapter 3 he is there whatever the state of the quest.
elseif be:FLGisOn(3) == 1 and be:FLGisOn(89) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<210,40,-90>/V<0,-90,0>")
end
-- Quest giver of Undead Yard, once flag 90 is on. Built the same way, with 416 set in his talk and 385 the middle of
-- his quest.
if be:FLGisOn(931) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(922) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<210,40,-130>/V<0,-90,0>")
elseif be:FLGisOn(931) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(922) == 1 and be:FLGisOn(416) == 0 and be:FLGisOn(385) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<210,40,-130>/V<0,-90,0>")
elseif be:FLGisOn(931) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(922) == 1 and be:FLGisOn(416) == 1 and be:FLGisOn(385) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<210,40,-130>/V<0,-90,0>")
elseif be:FLGisOn(931) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(922) == 1 and be:FLGisOn(416) == 0 and be:FLGisOn(385) == 1 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<210,40,-130>/V<0,-90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(923) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<210,40,-130>/V<0,-90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(923) == 1 and be:FLGisOn(416) == 0 and be:FLGisOn(385) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<210,40,-130>/V<0,-90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(923) == 1 and be:FLGisOn(416) == 1 and be:FLGisOn(385) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<210,40,-130>/V<0,-90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(923) == 1 and be:FLGisOn(416) == 0 and be:FLGisOn(385) == 1 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<210,40,-130>/V<0,-90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(924) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<210,40,-130>/V<0,-90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(924) == 1 and be:FLGisOn(416) == 0 and be:FLGisOn(385) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<210,40,-130>/V<0,-90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(924) == 1 and be:FLGisOn(416) == 1 and be:FLGisOn(385) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<210,40,-130>/V<0,-90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(924) == 1 and be:FLGisOn(416) == 0 and be:FLGisOn(385) == 1 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<210,40,-130>/V<0,-90,0>")
elseif be:FLGisOn(3) == 1 and be:FLGisOn(90) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<210,40,-130>/V<0,-90,0>")
end
-- Quest giver of Forbidden Shrine, once flag 91 is on; 417 and 386 are his flags. 68 (BelialVamdemon defeated) is
-- what his quest asks for.
if be:FLGisOn(931) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(931) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(935) == 1 and be:FLGisOn(417) == 0 and be:FLGisOn(386) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(931) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(417) == 1 and be:FLGisOn(386) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(931) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(417) == 0 and be:FLGisOn(386) == 1 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(931) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(935) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(935) == 1 and be:FLGisOn(417) == 0 and be:FLGisOn(386) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(417) == 1 and be:FLGisOn(386) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(417) == 0 and be:FLGisOn(386) == 1 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(935) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(935) == 1 and be:FLGisOn(417) == 0 and be:FLGisOn(386) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(417) == 1 and be:FLGisOn(386) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(417) == 0 and be:FLGisOn(386) == 1 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(935) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
elseif be:FLGisOn(3) == 1 and be:FLGisOn(91) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 3, "GENERATE", "V<270,40,-90>/V<0,90,0>")
end
-- Quest giver of Captive Dungeon, once flag 92 is on; 418 and 387 are his flags.
if be:FLGisOn(931) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(925) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(931) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(925) == 1 and be:FLGisOn(936) == 1 and be:FLGisOn(418) == 0 and be:FLGisOn(387) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(931) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(925) == 1 and be:FLGisOn(418) == 1 and be:FLGisOn(387) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(931) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(925) == 1 and be:FLGisOn(418) == 0 and be:FLGisOn(387) == 1 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(931) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(925) == 1 and be:FLGisOn(936) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(926) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(926) == 1 and be:FLGisOn(936) == 1 and be:FLGisOn(418) == 0 and be:FLGisOn(387) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(926) == 1 and be:FLGisOn(418) == 1 and be:FLGisOn(387) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(926) == 1 and be:FLGisOn(418) == 0 and be:FLGisOn(387) == 1 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(932) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(926) == 1 and be:FLGisOn(936) == 0 and 1 == 1 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(927) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(927) == 1 and be:FLGisOn(936) == 1 and be:FLGisOn(418) == 0 and be:FLGisOn(387) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(927) == 1 and be:FLGisOn(418) == 1 and be:FLGisOn(387) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(927) == 1 and be:FLGisOn(418) == 0 and be:FLGisOn(387) == 1 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(933) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(927) == 1 and be:FLGisOn(936) == 0 and be:FLGisOn(3) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
elseif be:FLGisOn(3) == 1 and be:FLGisOn(92) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 4, "GENERATE", "V<270,40,-130>/V<0,90,0>")
end
-- Digi-Elf n_digilff 0, the Call Keeper, who offers to call friends over to play together: always there, both
-- branches are the same.
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_digilff", 0, "GENERATE", "V<270,40,50>/V<0,-45,0>")
elseif be:FLGisOn(1) == 0 then
    be:sd("MODELCTRL", "n_digilff", 0, "GENERATE", "V<270,40,50>/V<0,-45,0>")
end
-- n_digilff 1 stands in the same place in every chapter.
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_digilff", 1, "GENERATE", "V<274,40,158.592>/V<0,-90,0>")
elseif be:FLGisOn(2) == 1 then
    be:sd("MODELCTRL", "n_digilff", 1, "GENERATE", "V<274,40,158.592>/V<0,-90,0>")
elseif be:FLGisOn(3) == 1 then
    be:sd("MODELCTRL", "n_digilff", 1, "GENERATE", "V<274,40,158.592>/V<0,-90,0>")
elseif be:FLGisOn(4) == 1 then
    be:sd("MODELCTRL", "n_digilff", 1, "GENERATE", "V<274,40,158.592>/V<0,-90,0>")
elseif be:FLGisOn(5) == 1 then
    be:sd("MODELCTRL", "n_digilff", 1, "GENERATE", "V<274,40,158.592>/V<0,-90,0>")
elseif be:FLGisOn(6) == 1 then
    be:sd("MODELCTRL", "n_digilff", 1, "GENERATE", "V<274,40,158.592>/V<0,-90,0>")
elseif be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_digilff", 1, "GENERATE", "V<274,40,158.592>/V<0,-90,0>")
end
-- n_digilff 2 is there only when Leomon is not. 20: Leomon is free, Goblin Fortress is done. What 82 stands for is
-- not known.
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_digilff", 2, "GENERATE", "V<60,10,-10>/V<0,180,0>")
elseif be:FLGisOn(2) == 1 and be:FLGisOn(20) == 0 then
    be:sd("MODELCTRL", "n_digilff", 2, "GENERATE", "V<60,10,-10>/V<0,180,0>")
elseif be:FLGisOn(4) == 1 and be:FLGisOn(82) == 1 then
    be:sd("MODELCTRL", "n_digilff", 2, "GENERATE", "V<60,10,-10>/V<0,180,0>")
elseif be:FLGisOn(5) == 1 then
    be:sd("MODELCTRL", "n_digilff", 2, "GENERATE", "V<60,10,-10>/V<0,180,0>")
elseif be:FLGisOn(6) == 1 then
    be:sd("MODELCTRL", "n_digilff", 2, "GENERATE", "V<60,10,-10>/V<0,180,0>")
elseif be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_digilff", 2, "GENERATE", "V<60,10,-10>/V<0,180,0>")
end
-- n_digilff 3 stands in the same place in every chapter.
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<240,40,-150>/V<0,0,0>")
elseif be:FLGisOn(2) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<240,40,-150>/V<0,0,0>")
elseif be:FLGisOn(3) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<240,40,-150>/V<0,0,0>")
elseif be:FLGisOn(4) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<240,40,-150>/V<0,0,0>")
elseif be:FLGisOn(5) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<240,40,-150>/V<0,0,0>")
elseif be:FLGisOn(6) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<240,40,-150>/V<0,0,0>")
elseif be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<240,40,-150>/V<0,0,0>")
end
-- Leomon is in the lobby from his rescue (20) until, in the chapter of Dry Land, flag 82 comes on.
if be:FLGisOn(2) == 1 and be:FLGisOn(20) == 1 then
    be:sd("MODELCTRL", "n_leomon", 0, "GENERATE", "V<85,10,-15>/V<0,-90,0>")
elseif be:FLGisOn(3) == 1 then
    be:sd("MODELCTRL", "n_leomon", 0, "GENERATE", "V<85,10,-15>/V<0,-90,0>")
elseif be:FLGisOn(4) == 1 and be:FLGisOn(82) == 0 then
    be:sd("MODELCTRL", "n_leomon", 0, "GENERATE", "V<85,10,-15>/V<0,-90,0>")
end
-- Agumon starts at the same point in every chapter.
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<180,40,101>/V<0,0,0>")
elseif be:FLGisOn(2) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<180,40,101>/V<0,0,0>")
elseif be:FLGisOn(3) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<180,40,101>/V<0,0,0>")
elseif be:FLGisOn(4) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<180,40,101>/V<0,0,0>")
elseif be:FLGisOn(5) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<180,40,101>/V<0,0,0>")
elseif be:FLGisOn(6) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<180,40,101>/V<0,0,0>")
elseif be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<180,40,101>/V<0,0,0>")
end
