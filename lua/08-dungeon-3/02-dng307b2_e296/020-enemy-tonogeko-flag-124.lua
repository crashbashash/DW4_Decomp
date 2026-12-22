-- ded_e_tonogeko.lua
-- Runs when the boss Tonogeko dies, unless all players are at 0 HP: plays the victory scene, opens doors 6 and 7 and
-- sets flag 124, so that the boss counts as beaten. Above the lowest difficulty it also sets flag 604.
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
be:DMsetSD("MODELCTRL", "e_tonogeko", 0, "MOVETRANS", "V<-200,10,300>/V<0,90,0>")
be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<-130,10,290>/V<0,-90,0>")
be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<-130,10,310>/V<0,-90,0>")
be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<-140,10,270>/V<0,-90,0>")
be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<-140,10,330>/V<0,-90,0>")
be:DMsetSD("SOUND", nil, -1, "PLAY", "BT_WIN03", 200)
be:DMsetSD("PLAYER", nil, -1, "SQ_ENJOY", 240)
be:DMsetSD("MODELCTRL", "g_d3door", 6, "SQ_SWON", 370)
be:DMsetSD("HITLANDMODEL", "doorwall07", 0, "OFFHIT", 385)
be:DMsetSD("MODELCTRL", "g_d3door", 7, "SQ_SWON", 370)
be:DMsetSD("HITLANDMODEL", "doorwall08", 0, "OFFHIT", 385)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
be:DMsetSD("SOUND", nil, -1, "PLAY", "DG_CAVE3", 60)
be:DMrun()
be:FLGset(124, 1)
if be:SYSgetDifficulty() > 0 then
    be:FLGset(604, 1)
end
