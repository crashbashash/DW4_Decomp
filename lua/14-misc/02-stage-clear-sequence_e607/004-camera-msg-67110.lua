-- gene02.lua
-- Runs when enemy group 02 of the practice stage, the MP Technique lesson, is beaten. Plays the victory scene,
-- refills every player's MP and fills the field with bushes, rocks and a box group (1, or 3 if flag 382 is on; no
-- script of this stage sets it). The pages then explain the Charge Attack, which is practised by breaking them.

-- Prepares the lesson: everybody stands still and the players' status panels (i_stpnl00 to i_stpnl04) close.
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
-- Ends the lesson: closes the message window, builds the status panels again and lets players and enemies act. It
-- creates no players.
local generatePlayer = function()
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "SQ_CLOSE")
    be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "!=0")
    local local_0
    be:DMsetSD("MODELCTRL", "i_stpnl00", 0, "GENERATE", "SQ_OPEN")
    for playerIndex = 0, 3 do
        if be:SYSisJoinPlayer(playerIndex) == 1 then
            -- Each player has a fixed place for his panel, from left to right; i_stpnl02 plays the sequence named
            -- after his Digimon.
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
-- The scene starts here: the players are stopped and the victory camera takes over.
be:DMsetSD("PLAYER", nil, -1, "OFCTRL", 180)
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "stageend", 220)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("ENEMY", nil, -1, "OFCTRL")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
local local_2
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        local maxMp = be:SYSctlPlayer("MP", "GETMMP", playerIndex, 0)
        -- Puts each player back at his starting place of entrance 0, the usual one.
        be:DMsetSD("PLAYER", be:SYSgetPlayerName(playerIndex), playerIndex, "MOVETRANS", be:PLAYERgetDataStr(0, playerIndex, 0))
        be:DMsetSD("PLAYER", nil, playerIndex, "SQ_WAIT")
        -- Adds the player's full MP, so the MP is refilled.
        be:DMsetSD("GAMERAM", nil, 0, "ADDMP", "I<" .. playerIndex .. ">/I<" .. maxMp .. ">")
    end
end
-- The players cheer until the victory camera has finished.
be:DMsetSD("PLAYER", nil, -1, "SQ_ENJOY", 10)
be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_DOIT")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("SOUND", nil, -1, "PLAY", "ST_COMMA", 80)
-- The screen goes dark; the obstacles are set up before it becomes light again.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT30", 50)
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLOUT30", "!=0")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
-- 16 bushes, 14 rocks of the first kind and 4 of the second, to be broken with the Charge Attack.
be:DMsetSD("MODELCTRL", "g_bush01z01", 0, "GENERATE", "V<-95,10,-40>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 1, "GENERATE", "V<-85,10,-40>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 2, "GENERATE", "V<-105,10,-30>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 3, "GENERATE", "V<-75,10,-30>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 4, "GENERATE", "V<-55,10,-30>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 5, "GENERATE", "V<-115,10,-20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 6, "GENERATE", "V<-55,10,-10>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 7, "GENERATE", "V<-45,10,0>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 8, "GENERATE", "V<-115,10,10>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 9, "GENERATE", "V<-45,10,10>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 10, "GENERATE", "V<-55,10,20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 11, "GENERATE", "V<-115,10,30>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 12, "GENERATE", "V<-95,10,30>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 13, "GENERATE", "V<-65,10,30>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 14, "GENERATE", "V<-85,10,40>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_bush01z01", 15, "GENERATE", "V<-75,10,40>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 0, "GENERATE", "V<-115,10,-30>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 1, "GENERATE", "V<-105,10,-20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 2, "GENERATE", "V<-105,10,10>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 3, "GENERATE", "V<-115,10,20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 4, "GENERATE", "V<-105,10,20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 5, "GENERATE", "V<-95,10,20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 6, "GENERATE", "V<-105,10,30>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 7, "GENERATE", "V<-65,10,-30>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 8, "GENERATE", "V<-75,10,-20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 9, "GENERATE", "V<-65,10,-20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 10, "GENERATE", "V<-55,10,-20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 11, "GENERATE", "V<-65,10,-10>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 12, "GENERATE", "V<-65,10,20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock01z01", 13, "GENERATE", "V<-55,10,30>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock02z01", 0, "GENERATE", "V<-110,10,-5>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock02z01", 1, "GENERATE", "V<-90,10,-20>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock02z01", 2, "GENERATE", "V<-60,10,5>/V<0,0,0>")
be:DMsetSD("MODELCTRL", "g_rock02z01", 3, "GENERATE", "V<-80,10,25>/V<0,0,0>")
-- The boxes among the obstacles. Breaking the first one leads on to the next lesson (hit_g_boxfield.lua,
-- ded_g_tcounter00.lua).
if be:FLGisOn(382) == 0 then
    be:DMsetSD("GENERATER", nil, -1, "START", "GBOX-01")
elseif be:FLGisOn(382) == 1 then
    be:DMsetSD("GENERATER", nil, -1, "START", "GBOX-03")
end
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30", 30)
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLIN30", "==0")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLIN30", "!=0")
-- The lesson begins: a window opens and each page waits for a button. First praise for the MP Techniques.
local_0()
mswk67110 = "TALKFONT05/font00/I<34>"
be:DMsetSD("MODELCTRL", "i_messwnsp", 0, "GENERATE", "SQ_OPEN")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67110)
be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISSEQNAME", "SQ_OPEN", "==0")
be:DMchkSD("MODELCTRL", "i_messwnsp", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
mswk67111 = "TALKFONT05/font00/I<35>"
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67111)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/CLR")
-- From here the Charge Attack: hold the button, wait for the energy to change colour, release it.
mswk67112 = "TALKFONT05/font00/I<36>"
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67112)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
mswk67113 = "TALKFONT05/font00/I<37>"
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67113)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
mswk67114 = "TALKFONT05/font00/I<38>"
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67114)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
-- When to release it, and that one such blow also breaks rocks and other obstacles.
mswk67115 = "TALKFONT05/font00/I<39>"
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67115)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
mswk67116 = "TALKFONT05/font00/I<40>"
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67116)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
-- The last pages set the task: break rocks and bushes and open the chest. No enemy group is started here.
mswk67117 = "TALKFONT05/font00/I<41>"
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67117)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
mswk67118 = "TALKFONT05/font00/I<42>"
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk67118)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT05/font00/SET")
be:DMsetSD("SELECTCTRL", "i_messky", 0, "GENERATE")
be:DMchkSD("MODELCTRL", "i_messky", 0, "ISRUN", "==0")
be:DMchkSD("SELECTCTRL", "i_messky", 0, "ISEND", "==0")
generatePlayer()
be:DMrun()
