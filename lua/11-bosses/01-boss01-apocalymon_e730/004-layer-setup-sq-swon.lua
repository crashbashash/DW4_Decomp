-- first.lua
-- Opens the Apocalymon fight when the stage begins: starts the boss music, plays the entry camera scene, starts enemy
-- group 0 and holds enemies still until the scene ends. Then opens the players' displays and the boss's HP bar; the
-- Gate Disk is barred.
be:DMsetSD("SOUND", nil, -1, "BGMSTOP")
be:sd("NDMWPANEL", nil, -1, "NOGATEDISK", "I<1>")
be:DMsetSD("SOUND", nil, -1, "PLAY", "AM_BOS01")
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "bs01_trn")
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "apFADE01")
be:DMsetSD("SOUND", nil, -1, "PLAYatPAUSE", "BT_BOSS1")
be:DMchkSD("SOUND", nil, -1, "ISALLREADY", "!=1")
be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "bs01_trn")
be:DMsetSD("SOUND", nil, -1, "PAUSEOFF", "BT_BOSS1")
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "entry")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR", 10)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN60")
be:DMsetSD("GENERATER", nil, -1, "START", "GENE-00", 360)
be:DMsetSD("ENEMY", nil, -1, "OFCTRL", 361)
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
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
be:DMsetSD("MODELCTRL", "g_b01base1", -1, "SQ_SWON")
be:DMsetSD("MODELCTRL", "g_b01base2", -1, "SQ_SWON")
be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
be:DMsetSD("STAGECTL", nil, -1, "PADINPUT", "ENABLE")
be:DMsetSD("ENEMY", nil, -1, "ONCTRL")
be:DMrun()
if not g_delayTime then
    g_delayTime = 910
end
local local_0
be:sd("MODELCTRL", "i_stpnl00", 0, "SQ_OPEN", g_delayTime)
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
be:sd("MODELCTRL", "i_bosshp01", 0, "GENERATE", "V<0,205,0>/SQ_OPEN", g_delayTime)
be:sd("METERCTRL", "bshp01", 0, "SETMODELHP", "f_apocaly/I<0>", g_delayTime + 10)
be:sd("SWITCHCTRL", nil, -1, "ALLON")
funcFirstLayerSet()
