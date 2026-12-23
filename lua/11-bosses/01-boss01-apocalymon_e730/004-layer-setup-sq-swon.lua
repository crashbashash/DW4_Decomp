-- first.lua
-- Opens the Apocalymon fight when the stage begins: starts the boss music, plays the entry camera scene, starts enemy
-- group 0 and holds the enemies still until the scene ends. After about 15 seconds the status panels of the players
-- who take part and the boss's HP bar open. The Gate Disk is barred.
be:DMsetSD("SOUND", nil, -1, "BGMSTOP")
-- The players cannot use the Gate Disk in this fight.
be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<1>")
be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_BOS01")
-- Three sounds are loaded but held; the scene waits until all are ready. Two are let go below, apFADE01 is not
-- started in this script.
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "bs01_trn")
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "apFADE01")
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "BT_BOSS1")
be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "!=1")
be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "bs01_trn")
be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "BT_BOSS1")
-- The entry camera scene begins, with the players' displays hidden and the picture growing light within a second.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 10)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN60")
-- The enemy group appears 6 seconds into the scene and is made to stand still one frame later.
be:DMsetSD("GENERATER", nil, -1, "START", "GENE-00", 360)
be:DMsetSD("ENEMY", nil, -1, "OFCTRL", 361)
-- Five copies of each of two stage objects are switched on: g_b01dmgf1 all at once, g_b01dmgf2 one after another, 42
-- frames apart. What they look like is not known.
be:DMsetSD("MODELCTRL", "g_b01dmgf1", 0, "SQ_SWON", 690)
be:DMsetSD("MODELCTRL", "g_b01dmgf1", 1, "SQ_SWON", 690)
be:DMsetSD("MODELCTRL", "g_b01dmgf1", 2, "SQ_SWON", 690)
be:DMsetSD("MODELCTRL", "g_b01dmgf1", 3, "SQ_SWON", 690)
be:DMsetSD("MODELCTRL", "g_b01dmgf1", 4, "SQ_SWON", 690)
be:DMsetSD("MODELCTRL", "g_b01dmgf2", 0, "SQ_SWON", 630)
be:DMsetSD("MODELCTRL", "g_b01dmgf2", 1, "SQ_SWON", 672)
be:DMsetSD("MODELCTRL", "g_b01dmgf2", 2, "SQ_SWON", 714)
be:DMsetSD("MODELCTRL", "g_b01dmgf2", 3, "SQ_SWON", 756)
be:DMsetSD("MODELCTRL", "g_b01dmgf2", 4, "SQ_SWON", 798)
-- When the camera scene is over: displays and usual camera back, players and enemies may act.
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
-- All copies of the two base objects are switched on; what this changes for the player is not known.
be:DMsetSD("MODELCTRL", "g_b01base1", -1, "SQ_SWON")
be:DMsetSD("MODELCTRL", "g_b01base2", -1, "SQ_SWON")
be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE")
be:DMsetSD("ENEMY", nil, -1, "ONCTRL")
be:DMrun()
-- Frames until the displays open, about 15 seconds, counted from the start of the script and not from the end of the
-- scene.
if not g_delayTime then
    g_delayTime = 910
end
local local_0
-- i_stpnl00 to i_stpnl05 are the parts of the status panels; from 01 on there is one copy for each player.
be:sd("MODELCTRL", "i_stpnl00", 0, "SQ_OPEN", g_delayTime)
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        if playerIndex == 0 then
            be:sd("MODELCTRL", "i_stpnl01", 0, "SQ_OPEN", g_delayTime)
            -- This part gets the name of the player's Digimon model as its sequence.
            be:sd("MODELCTRL", "i_stpnl02", 0, be:SYSgetPlayerName(playerIndex), g_delayTime)
            be:sd("MODELCTRL", "i_stpnl03", 0, "SQ_OPENWN", g_delayTime)
            be:sd("MODELCTRL", "i_stpnl04", 0, "SQ_OPENWN", g_delayTime)
            be:sd("MODELCTRL", "i_stpnl05", 0, "SQ_WAIT", g_delayTime)
        elseif playerIndex == 1 then
            -- Each further player's panel opens 5 frames after the one before.
            be:sd("MODELCTRL", "i_stpnl01", 1, "SQ_OPEN", g_delayTime + 5)
            be:sd("MODELCTRL", "i_stpnl02", 1, be:SYSgetPlayerName(playerIndex), g_delayTime + 5)
            be:sd("MODELCTRL", "i_stpnl03", 1, "SQ_OPENWN", g_delayTime + 5)
            be:sd("MODELCTRL", "i_stpnl04", 1, "SQ_OPENWN", g_delayTime + 5)
            be:sd("MODELCTRL", "i_stpnl05", 1, "SQ_WAIT", g_delayTime + 5)
        elseif playerIndex == 2 then
            be:sd("MODELCTRL", "i_stpnl01", 2, "SQ_OPEN", g_delayTime + 10)
            be:sd("MODELCTRL", "i_stpnl02", 2, be:SYSgetPlayerName(playerIndex), g_delayTime + 10)
            be:sd("MODELCTRL", "i_stpnl03", 2, "SQ_OPENWN", g_delayTime + 10)
            be:sd("MODELCTRL", "i_stpnl04", 2, "SQ_OPENWN", g_delayTime + 10)
            be:sd("MODELCTRL", "i_stpnl05", 2, "SQ_WAIT", g_delayTime + 10)
        elseif playerIndex == 3 then
            be:sd("MODELCTRL", "i_stpnl01", 3, "SQ_OPEN", g_delayTime + 15)
            be:sd("MODELCTRL", "i_stpnl02", 3, be:SYSgetPlayerName(playerIndex), g_delayTime + 15)
            be:sd("MODELCTRL", "i_stpnl03", 3, "SQ_OPENWN", g_delayTime + 15)
            be:sd("MODELCTRL", "i_stpnl04", 3, "SQ_OPENWN", g_delayTime + 15)
            be:sd("MODELCTRL", "i_stpnl05", 3, "SQ_WAIT", g_delayTime + 15)
        end
    end
end
-- The boss's HP bar; its meter follows the HP of Apocalymon (f_apocaly).
be:sd("MODELCTRL", "i_bosshp01", 0, "GENERATE", "V<0,205,0>/SQ_OPEN", g_delayTime)
be:sd("METERCTRL", "bshp01", 0, "SETMODELHP", "f_apocaly/I<0>", g_delayTime + 10)
-- Shows every part of the picture that can be switched; ALLON takes no value.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
