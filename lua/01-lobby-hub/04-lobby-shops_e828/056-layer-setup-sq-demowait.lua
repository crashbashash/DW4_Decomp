-- start.lua
-- Sets up the lobby shops once the stage's files are there: light, sounds, players and their displays, devices,
-- shopkeepers and visitors. It also works out anew the condition flags 908 to 936 (level, forms, cards, quests done,
-- difficulty, number of players, junk shop sum); of these, this script itself asks only for the level flags 908, 909
-- and 910.
funcStartLayerSet()
-- Only when the light setting of the options is not 0: other colours for two of the stage's lights.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.1,1.1,1.1>/V<1.1,1.1,1.1>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.2,0.35>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
-- The areas on the ground are paused while the stage is being set up.
be:sd("MATCTRL", nil, -1, "PAUSE")
funcPlayerSet()
-- Through entrances 0 and 1 the players come in visible and waiting; through any other they are hidden at first.
if be:PLAYERgetPos() == 0 then
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
elseif be:PLAYERgetPos() == 1 then
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
else
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
end
be:sd("MODELCTRL", "g_cytrerp2", 0, "GENERATE", "V<435,77,100>/V<0,0,0>")
be:sd("MODELCTRL", "g_junkconsz05", 0, "GENERATE", "V<360,70,270>/V<0,0,0>")
be:sd("MODELCTRL", "g_cytrerp2", 0, "SQ_POWERON")
-- Flag 3: Death Valley's boss is beaten. Flag 321: the junk console was hit and switched off, so the invisible wall
-- at it stays open. Flag 329 lets it be hit; no script of this stage sets it.
if be:FLGisOn(3) == 1 then
    if be:FLGisOn(321) == 1 then
        be:sd("MODELCTRL", "g_junkconsz05", 0, "SQ_SILENTON02")
        be:sd("HITLANDMODEL", "hitjunkconsz05", 0, "OFFHIT")
    elseif be:FLGisOn(329) == 1 then
        be:sd("MODELCTRL", "g_junkconsz05", 0, "SQ_SLON")
    end
end
-- The same again for flag 321, whatever the chapter.
if be:FLGisOn(321) == 1 then
    be:sd("MODELCTRL", "g_junkconsz05", 0, "SQ_SILENTON02")
    be:sd("HITLANDMODEL", "hitjunkconsz05", 0, "OFFHIT")
end
-- During the chapter of flag 3 (Death Valley's boss is beaten) other sounds play than the lobby's usual ones.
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
-- The cover over the picture starts out dark.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
local local_0
-- Counts the players: somebody playing alone gets copy 4 of the panel i_stpnl06, several get one each, side by side.
g_joincount = 0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        g_joincount = g_joincount + 1
    end
end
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
-- Flags 908, 909, 910: the first player has reached level 16, 46, 76. The talk of Digi-Elf n_digilfm 2 depends on
-- these levels.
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
-- Flags 922, 923, 924: the first player has at least 2, 5, 8 of the 16 Digimon forms. No script of this stage asks
-- for them.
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
-- Flags 925, 926, 927: the first player has at least 25, 35, 45 cards. No script of this stage asks for them.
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
-- Flags 928, 929, 930: all seven quests, Barbarian Cave to Item Road, are done on normal (426 to 432), hard (433 to
-- 439), very hard (440 to 446). No script of this stage asks for them.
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
-- Exactly one of these is on, by the difficulty: 931 normal, 932 hard, 933 very hard. They belong to the quest board;
-- no script of this stage asks for them.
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
-- Flag 935: one player; Prince Mamemon's talk asks for it, but sets it anew itself first. Flag 936: at most two
-- players; no script of this stage asks for it.
be:FLGset(935, 0)
if be:SYSgetPlayerNinzu() == 1 then
    be:FLGset(935, 1)
end
be:FLGset(936, 0)
if be:SYSgetPlayerNinzu() <= 2 then
    be:FLGset(936, 1)
end
-- Flags 912 to 920: how high the junk shop's sum in counter 1 has risen. Only the highest step reached is on, none
-- below 1000. No script of this stage asks for these flags.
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
-- The shopkeepers n_digilfm 0 (weapons) and 1 (chips). Both branches are the same, so they are there in every
-- chapter; the same holds for the other pairs of branches below.
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 0, "GENERATE", "V<-40,40,260>/V<0,-90,0>")
elseif be:FLGisOn(1) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 0, "GENERATE", "V<-40,40,260>/V<0,-90,0>")
end
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<160,40,260>/V<0,90,0>")
elseif be:FLGisOn(1) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 1, "GENERATE", "V<160,40,260>/V<0,90,0>")
end
-- Digi-Elf 2 is there once flag 98 (valley river story event) is on. The cases by level and flag 86 (main story
-- cleared) all place him alike; only his talk differs.
if be:FLGisOn(98) == 1 and be:FLGisOn(908) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<60,40,440>/V<0,0,0>")
elseif be:FLGisOn(98) == 1 and be:FLGisOn(908) == 1 and be:FLGisOn(909) == 0 and be:FLGisOn(86) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<60,40,440>/V<0,0,0>")
elseif be:FLGisOn(98) == 1 and be:FLGisOn(909) == 1 and be:FLGisOn(910) == 0 and be:FLGisOn(86) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<60,40,440>/V<0,0,0>")
elseif be:FLGisOn(98) == 1 and be:FLGisOn(910) == 1 and be:FLGisOn(86) == 0 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<60,40,440>/V<0,0,0>")
elseif be:FLGisOn(98) == 1 and be:FLGisOn(910) == 1 and be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<60,40,440>/V<0,0,0>")
elseif be:FLGisOn(98) == 1 and be:FLGisOn(908) == 1 and be:FLGisOn(909) == 0 and be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<60,40,440>/V<0,0,0>")
elseif be:FLGisOn(98) == 1 and be:FLGisOn(909) == 1 and be:FLGisOn(910) == 0 and be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_digilfm", 2, "GENERATE", "V<60,40,440>/V<0,0,0>")
end
-- Digi-Elf n_digilff 0 keeps the disk shop, 1 the armor shop.
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_digilff", 0, "GENERATE", "V<60,40,160>/V<0,180,0>")
elseif be:FLGisOn(1) == 0 then
    be:sd("MODELCTRL", "n_digilff", 0, "GENERATE", "V<60,40,160>/V<0,180,0>")
end
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_digilff", 1, "GENERATE", "V<60,40,360>/V<0,0,0>")
elseif be:FLGisOn(1) == 0 then
    be:sd("MODELCTRL", "n_digilff", 1, "GENERATE", "V<60,40,360>/V<0,0,0>")
end
-- Digi-Elves 2 and 3 only chat. They are there in each chapter (flags 1 to 6) and after the final boss (86), always
-- at the same place; the chapter changes only their talk.
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_digilff", 2, "GENERATE", "V<370,70,375>/V<0,0,0>")
elseif be:FLGisOn(2) == 1 then
    be:sd("MODELCTRL", "n_digilff", 2, "GENERATE", "V<370,70,375>/V<0,0,0>")
elseif be:FLGisOn(3) == 1 then
    be:sd("MODELCTRL", "n_digilff", 2, "GENERATE", "V<370,70,375>/V<0,0,0>")
elseif be:FLGisOn(4) == 1 then
    be:sd("MODELCTRL", "n_digilff", 2, "GENERATE", "V<370,70,375>/V<0,0,0>")
elseif be:FLGisOn(5) == 1 then
    be:sd("MODELCTRL", "n_digilff", 2, "GENERATE", "V<370,70,375>/V<0,0,0>")
elseif be:FLGisOn(6) == 1 then
    be:sd("MODELCTRL", "n_digilff", 2, "GENERATE", "V<370,70,375>/V<0,0,0>")
elseif be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_digilff", 2, "GENERATE", "V<370,70,375>/V<0,0,0>")
end
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<360,70,50>/V<0,0,0>")
elseif be:FLGisOn(2) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<360,70,50>/V<0,0,0>")
elseif be:FLGisOn(3) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<360,70,50>/V<0,0,0>")
elseif be:FLGisOn(4) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<360,70,50>/V<0,0,0>")
elseif be:FLGisOn(5) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<360,70,50>/V<0,0,0>")
elseif be:FLGisOn(6) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<360,70,50>/V<0,0,0>")
elseif be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_digilff", 3, "GENERATE", "V<360,70,50>/V<0,0,0>")
end
-- Digi-Elf n_digilff 4 keeps the bank.
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_digilff", 4, "GENERATE", "V<192,40,128>/V<0,-45,0>")
elseif be:FLGisOn(1) == 0 then
    be:sd("MODELCTRL", "n_digilff", 4, "GENERATE", "V<192,40,128>/V<0,-45,0>")
end
-- MetalEtemon of the junk shop. Flag 594 (set when the junk shop is left) makes no difference here, only in his talk.
if be:FLGisOn(594) == 0 then
    be:sd("MODELCTRL", "n_metete", 0, "GENERATE", "V<407.5,70,285>/V<0,-45,0>")
elseif be:FLGisOn(594) == 1 then
    be:sd("MODELCTRL", "n_metete", 0, "GENERATE", "V<407.5,70,285>/V<0,-45,0>")
end
-- Prince Mamemon is there once flag 396 is on. Flags 396 to 403 are set one after another in keychain.lua, each with
-- a reward for disk items; all the steps place him alike.
if be:FLGisOn(396) == 1 and be:FLGisOn(397) == 0 and 1 == 1 then
    be:sd("MODELCTRL", "n_prmame", 0, "GENERATE", "V<295,70,270>/V<0,-90,0>")
elseif be:FLGisOn(397) == 1 and be:FLGisOn(398) == 0 and 1 == 1 then
    be:sd("MODELCTRL", "n_prmame", 0, "GENERATE", "V<295,70,270>/V<0,-90,0>")
elseif be:FLGisOn(398) == 1 and be:FLGisOn(399) == 0 and 1 == 1 then
    be:sd("MODELCTRL", "n_prmame", 0, "GENERATE", "V<295,70,270>/V<0,-90,0>")
elseif be:FLGisOn(399) == 1 and be:FLGisOn(400) == 0 and 1 == 1 then
    be:sd("MODELCTRL", "n_prmame", 0, "GENERATE", "V<295,70,270>/V<0,-90,0>")
elseif be:FLGisOn(400) == 1 and be:FLGisOn(401) == 0 and 1 == 1 then
    be:sd("MODELCTRL", "n_prmame", 0, "GENERATE", "V<295,70,270>/V<0,-90,0>")
elseif be:FLGisOn(401) == 1 and be:FLGisOn(402) == 0 and 1 == 1 then
    be:sd("MODELCTRL", "n_prmame", 0, "GENERATE", "V<295,70,270>/V<0,-90,0>")
elseif be:FLGisOn(402) == 1 and be:FLGisOn(403) == 0 and 1 == 1 then
    be:sd("MODELCTRL", "n_prmame", 0, "GENERATE", "V<295,70,270>/V<0,-90,0>")
elseif be:FLGisOn(403) == 1 and 1 == 1 then
    be:sd("MODELCTRL", "n_prmame", 0, "GENERATE", "V<295,70,270>/V<0,-90,0>")
end
-- Agumon, Veemon, Guilmon and Dorumon: there in each chapter (flags 1 to 6) and after the final boss (86), at the
-- same place each time. Only their talks follow the chapter.
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<-30,40,330>/V<0,0,0>")
elseif be:FLGisOn(2) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<-30,40,330>/V<0,0,0>")
elseif be:FLGisOn(3) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<-30,40,330>/V<0,0,0>")
elseif be:FLGisOn(4) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<-30,40,330>/V<0,0,0>")
elseif be:FLGisOn(5) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<-30,40,330>/V<0,0,0>")
elseif be:FLGisOn(6) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<-30,40,330>/V<0,0,0>")
elseif be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_agumon", 0, "GENERATE", "V<-30,40,330>/V<0,0,0>")
end
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_vmon", 0, "GENERATE", "V<150,40,190>/V<0,0,0>")
elseif be:FLGisOn(2) == 1 then
    be:sd("MODELCTRL", "n_vmon", 0, "GENERATE", "V<150,40,190>/V<0,0,0>")
elseif be:FLGisOn(3) == 1 then
    be:sd("MODELCTRL", "n_vmon", 0, "GENERATE", "V<150,40,190>/V<0,0,0>")
elseif be:FLGisOn(4) == 1 then
    be:sd("MODELCTRL", "n_vmon", 0, "GENERATE", "V<150,40,190>/V<0,0,0>")
elseif be:FLGisOn(5) == 1 then
    be:sd("MODELCTRL", "n_vmon", 0, "GENERATE", "V<150,40,190>/V<0,0,0>")
elseif be:FLGisOn(6) == 1 then
    be:sd("MODELCTRL", "n_vmon", 0, "GENERATE", "V<150,40,190>/V<0,0,0>")
elseif be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_vmon", 0, "GENERATE", "V<150,40,190>/V<0,0,0>")
end
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<-10,40,170>/V<0,0,0>")
elseif be:FLGisOn(2) == 1 then
    be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<-10,40,170>/V<0,0,0>")
elseif be:FLGisOn(3) == 1 then
    be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<-10,40,170>/V<0,0,0>")
elseif be:FLGisOn(4) == 1 then
    be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<-10,40,170>/V<0,0,0>")
elseif be:FLGisOn(5) == 1 then
    be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<-10,40,170>/V<0,0,0>")
elseif be:FLGisOn(6) == 1 then
    be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<-10,40,170>/V<0,0,0>")
elseif be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<-10,40,170>/V<0,0,0>")
end
if be:FLGisOn(1) == 1 then
    be:sd("MODELCTRL", "n_dorumon", 0, "GENERATE", "V<130,40,350>/V<0,0,0>")
elseif be:FLGisOn(2) == 1 then
    be:sd("MODELCTRL", "n_dorumon", 0, "GENERATE", "V<130,40,350>/V<0,0,0>")
elseif be:FLGisOn(3) == 1 then
    be:sd("MODELCTRL", "n_dorumon", 0, "GENERATE", "V<130,40,350>/V<0,0,0>")
elseif be:FLGisOn(4) == 1 then
    be:sd("MODELCTRL", "n_dorumon", 0, "GENERATE", "V<130,40,350>/V<0,0,0>")
elseif be:FLGisOn(5) == 1 then
    be:sd("MODELCTRL", "n_dorumon", 0, "GENERATE", "V<130,40,350>/V<0,0,0>")
elseif be:FLGisOn(6) == 1 then
    be:sd("MODELCTRL", "n_dorumon", 0, "GENERATE", "V<130,40,350>/V<0,0,0>")
elseif be:FLGisOn(86) == 1 then
    be:sd("MODELCTRL", "n_dorumon", 0, "GENERATE", "V<130,40,350>/V<0,0,0>")
end
