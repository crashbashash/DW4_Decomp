-- ded_g_tcounter00.lua
-- Runs when the g_tcounter00 object, which appears with the first broken box, plays SQ_FINISH: the Charge Attack
-- lesson of the practice stage is over. A scene praises the players, refills their MP, sets up the field anew and
-- explains the final lesson, to defeat all enemies; then two enemy groups come.

-- Before the talk: players and enemies stand still and the status panels close.
local local_0 = function()
    be:DMsetSD("ENEMY", nil, -1, "OFCTRL")
    be:DMsetSD("PLAYER", nil, -1, "OFCTRL")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_stpnl00", -1, "SQ_CLOSE")
    be:DMsetSD("MODELCTRL", "i_stpnl01", -1, "SQ_CLOSE")
    be:DMsetSD("MODELCTRL", "i_stpnl02", -1, "SQ_CLOSEWN")
    be:DMsetSD("MODELCTRL", "i_stpnl03", -1, "SQ_CLOSEWN")
    be:DMsetSD("MODELCTRL", "i_stpnl04", -1, "SQ_CLOSEWN")
end
-- After the talk: closes the message window, puts the joined players' status panels back in their four places and
-- lets everybody act again.
local generatePlayer = function()
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "SQ_CLOSE")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "!=0")
    local local_0
    be:DMsetSD("MODELCTRL", "i_stpnl00", 0, "GENERATE", "SQ_OPEN")
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            if playerIndex == 0 then
                be:DMsetSD("MODELCTRL", "i_stpnl01", 0, "GENERATE", "V<-260,-160,0>/SQ_OPEN")
                be:DMsetSD("MODELCTRL", "i_stpnl02", 0, "GENERATE", "V<-260,-160,0>/" .. be:SYSgetPlayerName(playerIndex))
                be:DMsetSD("MODELCTRL", "i_stpnl03", 0, "GENERATE", "V<-260,-160,0>/SQ_OPENWN")
                be:DMsetSD("MODELCTRL", "i_stpnl04", 0, "GENERATE", "V<-260,-160,0>/SQ_OPENWN")
            elseif playerIndex == 1 then
                be:DMsetSD("MODELCTRL", "i_stpnl01", 1, "GENERATE", "V<-110,-160,0>/SQ_OPEN")
                be:DMsetSD("MODELCTRL", "i_stpnl02", 1, "GENERATE", "V<-110,-160,0>/" .. be:SYSgetPlayerName(playerIndex))
                be:DMsetSD("MODELCTRL", "i_stpnl03", 1, "GENERATE", "V<-110,-160,0>/SQ_OPENWN")
                be:DMsetSD("MODELCTRL", "i_stpnl04", 1, "GENERATE", "V<-110,-160,0>/SQ_OPENWN")
            elseif playerIndex == 2 then
                be:DMsetSD("MODELCTRL", "i_stpnl01", 2, "GENERATE", "V<40,-160,0>/SQ_OPEN")
                be:DMsetSD("MODELCTRL", "i_stpnl02", 2, "GENERATE", "V<40,-160,0>/" .. be:SYSgetPlayerName(playerIndex))
                be:DMsetSD("MODELCTRL", "i_stpnl03", 2, "GENERATE", "V<40,-160,0>/SQ_OPENWN")
                be:DMsetSD("MODELCTRL", "i_stpnl04", 2, "GENERATE", "V<40,-160,0>/SQ_OPENWN")
            elseif playerIndex == 3 then
                be:DMsetSD("MODELCTRL", "i_stpnl01", 3, "GENERATE", "V<190,-160,0>/SQ_OPEN")
                be:DMsetSD("MODELCTRL", "i_stpnl02", 3, "GENERATE", "V<190,-160,0>/" .. be:SYSgetPlayerName(playerIndex))
                be:DMsetSD("MODELCTRL", "i_stpnl03", 3, "GENERATE", "V<190,-160,0>/SQ_OPENWN")
                be:DMsetSD("MODELCTRL", "i_stpnl04", 3, "GENERATE", "V<190,-160,0>/SQ_OPENWN")
            end
        end
    end
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMsetSD("ENEMY", nil, -1, "ONCTRL")
    be:DMsetSD("PLAYER", nil, -1, "ONCTRL")
end
-- The victory scene with its own camera, stageend.
be:DMsetSD("PLAYER", nil, -1, "OFCTRL", 180)
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "stageend", 220)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("ENEMY", nil, -1, "OFCTRL")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
local local_2
-- Each joined player is put back at his starting place and gets his full MP.
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        local maxMp = be:SYSctlPlayer("MP", "GETMMP", playerIndex, 0)
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "MOVETRANS", be:PLAYERgetDataStr(0, playerIndex, 0))
        be:DMsetSD("PLAYER", nil, playerIndex, "SQ_WAIT")
        be:DMsetSD("GAMERAM", nil, 0, "ADDMP", "I<" .. playerIndex .. ">/I<" .. maxMp .. ">")
    end
end
-- The players cheer.
be:DMsetSD("PLAYER", nil, -1, "SQ_ENJOY", 10)
be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_COMMA", 80)
-- What is left of the bushes and rocks of the lesson before vanishes, then the screen goes dark.
be:DMsetSD("MODELCTRL", "g_bush01z01", -1, "SQ_ERAS")
be:DMsetSD("MODELCTRL", "g_rock01z01", -1, "SQ_ERAS")
be:DMsetSD("MODELCTRL", "g_rock02z01", -1, "SQ_ERAS")
be:DMsetSD("MODELCTRL", "x_rock01z01", -1, "SQ_ERAS")
be:DMsetSD("MODELCTRL", "x_rock02z01", -1, "SQ_ERAS")
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30", 50)
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLOUT30", "!=0")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
-- While it is dark, new rocks and bushes are set up for the final lesson.
be:DMsetSD("MODELCTRL", "g_rock01z01", 1, "GENERATE", "V<-105,10,-20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 2, "GENERATE", "V<-105,10,10>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 4, "GENERATE", "V<-105,10,20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 5, "GENERATE", "V<-95,10,20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 8, "GENERATE", "V<-75,10,-20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 9, "GENERATE", "V<-65,10,-20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 11, "GENERATE", "V<-65,10,-10>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 12, "GENERATE", "V<-65,10,20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 14, "GENERATE", "V<5,10,-10>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 15, "GENERATE", "V<25,10,10>/V<0,0,0>")
-- Flag 382 chooses between two sets of box and enemy groups in the whole stage; no script here sets it, and what it
-- stands for is not known.
if be:FLGisOn(382) == 0 then
    be:DMsetSD("GENERATER", nil, -1, "START", "GBOX-02")
elseif be:FLGisOn(382) == 1 then
    be:DMsetSD("GENERATER", nil, -1, "START", "GBOX-04")
end
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 30)
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLIN30", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLIN30", "!=0")
local_0()
-- Five pages, each waiting for a button of player 1. The first praises the players for mastering the Charge Attack.
mswk67119 = "TALKFONT05/font00/I<0>"
be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "GENERATE", "SQ_OPEN")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67119)
be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISSEQNAME", "SQ_OPEN", "==0")
be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET", 2)
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 2)
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
-- The final lesson: defeat all enemies with the moves learned, and combine them.
mswk67120 = "TALKFONT05/font00/I<1>"
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67120)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET", 2)
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 2)
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
mswk67121 = "TALKFONT05/font00/I<2>"
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67121)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET", 2)
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 2)
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
-- A hint that doors open and bridges appear once all enemies are beaten, then a good luck wish.
mswk67122 = "TALKFONT05/font00/I<3>"
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67122)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET", 2)
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 2)
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
mswk67123 = "TALKFONT05/font00/I<4>"
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67123)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET", 2)
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE", 2)
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
-- Two enemy groups of the final lesson: 03 and 04 for one or two players, 05 and 06 for three or four; a or b by flag
-- 382.
if be:FLGisOn(382) == 0 then
    if be:SYSgetPlayerNinzu() <= 2 then
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-a03")
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-a04")
    elseif be:SYSgetPlayerNinzu() >= 3 then
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-a05")
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-a06")
    end
elseif be:FLGisOn(382) == 1 then
    if be:SYSgetPlayerNinzu() <= 2 then
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-b03")
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-b04")
    elseif be:SYSgetPlayerNinzu() >= 3 then
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-b05")
        be:DMsetSD("GENERATER", nil, -1, "START", "GENE-b06")
    end
end
generatePlayer()
be:DMrun()
