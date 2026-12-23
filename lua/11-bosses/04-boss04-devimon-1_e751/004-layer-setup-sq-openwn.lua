-- first.lua
-- Runs when the Devimon boss stage begins: starts the boss music, plays the entry camera scene in which enemy group 0
-- appears, then opens the players' displays and the boss's HP bar and resets the variables of the fight. The Gate
-- Disk cannot be used from here on.
be:DMsetSD("SOUND", nil, -1, "BGMSTOP")
-- The players cannot use the Gate Disk in this fight.
be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<1>")
be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_BOS01")
-- Three sounds are made ready but held; PAUSEOFF starts each at its moment: BT_DEVI1 now, d1TRNS01 when the group
-- appears, d1FADE01 only in the scene of Devimon's death.
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "d1TRNS01")
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "d1FADE01")
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "BT_DEVI1")
-- Waits until all sounds are ready, so that the entry scene does not begin without them.
be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "!=1")
be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "BT_DEVI1")
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 10)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN60")
-- Three and a half seconds into the scene enemy group 0 appears; the enemies are held still until the scene is over.
be:DMsetSD("GENERATER", nil, -1, "START", "GENE-00", 210)
be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "d1TRNS01", 210)
be:DMsetSD("ENEMY", nil, -1, "OFCTRL", 211)
-- When the camera scene is over: usual camera, displays back, and players and enemies may act.
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET")
be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT", 2)
be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE", 2)
be:DMsetSD("ENEMY", nil, -1, "ONCTRL", 3)
be:DMrun()
-- Frames until the displays open, nearly nine seconds, unless another value was set before. The displays so come up
-- late, after the opening of the stage.
if not g_delayTime then
    g_delayTime = 520
end
local local_0
be:sd("MODELCTRL", "i_stpnl00", 0, "SQ_OPEN", g_delayTime)
-- The parts i_stpnl01 to 05 make up a player's status panel; part 02 is told the name of his Digimon. Each further
-- player's panel opens 5 frames later.
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        if playerIndex == 0 then
            be:sd("MODELCTRL", "i_stpnl01", 0, "SQ_OPEN", g_delayTime)
            be:sd("MODELCTRL", "i_stpnl02", 0, be:SYSgetPlayerName(playerIndex), g_delayTime)
            be:sd("MODELCTRL", "i_stpnl03", 0, "SQ_OPENWN", g_delayTime)
            be:sd("MODELCTRL", "i_stpnl04", 0, "SQ_OPENWN", g_delayTime)
            be:sd("MODELCTRL", "i_stpnl05", 0, "SQ_WAIT", g_delayTime)
        elseif playerIndex == 1 then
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
-- Devimon's HP bar at the top of the fight's displays; it follows the HP of f_devl1, copy 0.
be:sd("MODELCTRL", "i_bosshp04", 0, "GENERATE", "V<0,205,0>/SQ_OPEN", g_delayTime)
be:sd("METERCTRL", "bshp04", 0, "SETMODELHP", "f_devl1/I<0>", g_delayTime + 10)
-- One for each f_devl1b copy, 0 to 2. While it is 0, the bm... scripts may make that copy play SQ_DROUND1. What it
-- stands for is not known.
g_bPosCheck0 = 0
g_bPosCheck1 = 0
g_bPosCheck2 = 0
-- Which of the six warp places at the arena's edge is taken. wap_f_devl1.lua counts them from 0, this list from 1.
g_Poschk = {0, 0, 0, 0, 0, 0}
-- How many e_mecha4bs are in play, and below it the count for f_devl1b, the model they evolve into.
g_mecha4live = 0
g_devl1blive = 0
-- What Devimon is doing: 1 at the arena's edge after a warp, 3 in his attack SQ_ATCKON1, 2 otherwise, as at the
-- start. Only at 2 can he be bound.
g_act = 2
g_devl1chgCount = 0
-- Shows every part of the stage's picture; the command takes no value.
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
