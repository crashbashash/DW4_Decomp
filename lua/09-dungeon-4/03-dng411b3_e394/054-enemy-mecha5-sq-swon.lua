-- ded_e_mecha5.lua
-- When the boss e_mecha5 dies and a player still has HP, plays the victory scene, opens doors 17 and 18 and sets flag
-- 156, which keeps door 18 open on later visits. Above the lowest difficulty it also sets flag 608.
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
be:sd("MODELCTRL", nil, -1, "OFCTRL")
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "sbossafter")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("MODELCTRL", "e_mecha5", 0, "MOVETRANS", "V<-80,10,260>/V<0,-90,0>")
be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<-150,10,270>/V<0,90,0>")
be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<-150,10,250>/V<0,90,0>")
be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<-140,10,290>/V<0,90,0>")
be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<-140,10,230>/V<0,90,0>")
be:DMsetSD("SOUND", nil, -1, "PLAY", "BT_WIN03", 200)
be:DMsetSD("PLAYER", nil, -1, "SQ_ENJOY", 240)
be:DMsetSD("MODELCTRL", "g_d4door", 17, "SQ_SWON", 370)
be:DMsetSD("HITLANDMODEL", "doorwall18", 0, "OFFHIT", 385)
be:DMsetSD("MODELCTRL", "g_d4door", 18, "SQ_SWON", 370)
be:DMsetSD("HITLANDMODEL", "doorwall19", 0, "OFFHIT", 385)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
be:DMsetSD("SOUND", nil, -1, "PLAY", "DG_CAVE4", 60)
be:DMrun()
be:FLGset(156, 1)
if be:SYSgetDifficulty() > 0 then
    be:FLGset(608, 1)
end
