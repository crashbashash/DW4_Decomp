-- ded_e_anomalo.lua
-- Runs from the death sequences of the boss Anomalo. If a player is still alive, plays the victory scene with a
-- message chosen by the players' remaining HP, opens doors 8 and 9, and sets flags 130 (boss beaten, so matg11.lua
-- does not play the boss scene again) and 387 (the middle of the quest Captive Dungeon).
local playerIndex
local total = 0
for playerIndex2 = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex2) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex2, 0)
    end
end
-- Nobody has HP left: no victory.
if total == 0 then
    return
end
-- All models stand still during the scene; the camera shows the boss's end, with the players placed in front of him.
be:sd("MODELCTRL", nil, -1, "OFCTRL")
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "sbossafter")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("MODELCTRL", "e_anomalo", 0, "MOVETRANS", "V<-60,10,-1080>/V<0,0,0>")
be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<-60,10,-1010>/V<0,180,0>")
be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<-70,10,-1010>/V<0,180,0>")
be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<-30,10,-1020>/V<0,180,0>")
be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<-90,10,-1020>/V<0,180,0>")
-- Player 1 walks forward, the victory music plays, then all players celebrate.
be:DMsetSD("PLAYER", nil, 0, "SQ_DEMOWALK", 200)
be:DMsetSD("SOUND", nil, -1, "PLAY", "BT_WIN03", 270)
be:DMsetSD("PLAYER", nil, 0, "SQ_DEMOWAIT", 305)
-- Removes every copy of the object g_000boost1; what it is, is not shown here.
be:DMsetSD("MODELCTRL", "g_000boost1", -1, "SQ_DDMG", 305)
be:DMsetSD("PLAYER", nil, -1, "SQ_ENJOY", 310)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
be:DMchkSD("PLAYER", be:SYSgetPlayerName(0), 0, "ISSEQNAME", "SQ_ENJOY", "!=0")
-- The players' displays are hidden and a message window opens. The three variables are the state of the talk for the
-- message helpers.
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
g_talk = "mess"
g_page = 0
g_messPlayerNo = 0
-- The HP left of all players together, as a percentage of the most they can have (local_4).
local total2 = 0
local total3 = 0
for playerIndex2 = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex2) == 1 then
        total2 = total2 + be:SYSctlPlayer("HP", "GETHP", playerIndex2, 0)
        total3 = total3 + be:SYSctlPlayer("HP", "GETMHP", playerIndex2, 0)
    end
end
local local_4 = total2 * 100 / total3
-- playerIndex never got a value (nil), so this does not go through the players; whose HP the game takes then is not
-- shown.
if be:SYSctlPlayer("HP", "GETHP", playerIndex, 0) == 1 then
    -- The result of the fight: 566 HP of exactly 1, 563 below 80 percent, 564 below 100, 565 full HP.
    be:FLGset(566, 1)
elseif local_4 < 80 then
    be:FLGset(563, 1)
elseif local_4 < 100 then
    be:FLGset(564, 1)
else
    be:FLGset(565, 1)
end
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "==0")
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "==0")
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISSEQNAME", "SQ_OPEN", "!=0")
funcOneMessage(mswk61069)
-- The second page depends on the result. No script of this stage clears these flags, so one left on from earlier can
-- win here.
if be:FLGisOn(566) == 1 then
    funcOneMessage(mswk61087)
elseif be:FLGisOn(565) == 1 then
    funcOneMessage(mswk61089)
elseif be:FLGisOn(564) == 1 then
    funcOneMessage(mswk61088)
else
    funcOneMessage(mswk61070)
end
be:DMsetSD("MODELCTRL", "i_messwn", 0, "SQ_CLOSE")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET", 10)
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET", 10)
be:DMchkSD("MODELCTRL", "i_messwn", 0, "ISRUN", "!=0")
-- The camera shows doors 8 and 9 opening; their invisible walls go too.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "sbossdoor")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("MODELCTRL", "g_d2door", 8, "SQ_SWON", 20)
be:DMsetSD("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 35)
be:DMsetSD("MODELCTRL", "g_d2door", 9, "SQ_SWON", 20)
be:DMsetSD("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 35)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
-- Back to the usual camera; everybody can act again and the quest music returns.
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_THEME", 60)
be:DMrun()
be:FLGset(130, 1)
-- 387: the middle of the quest is reached. No script of this stage asks for it.
be:FLGset(387, 1)
