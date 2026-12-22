-- ded_e_ldknight.lua
-- When the boss e_ldknight dies and a player still has HP, plays the victory scene and opens doors. The first win
-- opens doors 21 and 22 and sets flag 208; the second opens 22 and 23 and sets flags 250 and 450 (Cursed Dungeon: its
-- boss is beaten, hard).
local local_0
local total = 0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
    end
end
if total == 0 then
    return
end
if be:FLGisOn(208) == 0 then
    be:sd("MODELCTRL", nil, -1, "OFCTRL")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "sbossafter")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMsetSD("MODELCTRL", "e_ldknight", 0, "MOVETRANS", "V<660,10,-680>/V<0,0,0>")
    be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<670,10,-610>/V<0,180,0>")
    be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<650,10,-610>/V<0,180,0>")
    be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<690,10,-620>/V<0,180,0>")
    be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<630,10,-620>/V<0,180,0>")
    be:DMsetSD("SOUND", nil, -1, "PLAY", "BT_WIN03", 300)
    be:DMsetSD("PLAYER", nil, -1, "SQ_ENJOY", 340)
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
    g_talk = "mess"
    g_page = 0
    g_messPlayerNo = 0
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    funcOneMessage(mswk61094)
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "sbossdoor")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMsetSD("MODELCTRL", "g_d4door", 21, "SQ_SWON", 20)
    be:DMsetSD("HITLANDMODEL", "doorwall22", 0, "OFFHIT", 35)
    be:DMsetSD("MODELCTRL", "g_d4door", 22, "SQ_SWON", 20)
    be:DMsetSD("HITLANDMODEL", "doorwall23", 0, "OFFHIT", 35)
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
    be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_THEME", 60)
    be:DMrun()
    be:FLGset(208, 1)
else
    be:sd("MODELCTRL", nil, -1, "OFCTRL")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "sbossafter2")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMsetSD("MODELCTRL", "e_ldknight", 0, "MOVETRANS", "V<660,10,-880>/V<0,0,0>")
    be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<670,10,-810>/V<0,180,0>")
    be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<650,10,-810>/V<0,180,0>")
    be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<690,10,-820>/V<0,180,0>")
    be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<630,10,-820>/V<0,180,0>")
    be:DMsetSD("SOUND", nil, -1, "PLAY", "BT_WIN03", 300)
    be:DMsetSD("PLAYER", nil, -1, "SQ_ENJOY", 340)
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
    be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
    g_talk = "mess"
    g_page = 0
    g_messPlayerNo = 0
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
    funcOneMessage(mswk61094)
    be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
    be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
    be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "sbossdoor2")
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
    be:DMsetSD("MODELCTRL", "g_d4door", 22, "SQ_SWON", 20)
    be:DMsetSD("HITLANDMODEL", "doorwall23", 0, "OFFHIT", 35)
    be:DMsetSD("MODELCTRL", "g_d4door", 23, "SQ_SWON", 20)
    be:DMsetSD("HITLANDMODEL", "doorwall24", 0, "OFFHIT", 35)
    be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
    be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
    be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_THEME", 60)
    be:DMrun()
    be:FLGset(250, 1)
    be:FLGset(450, 1)
end
