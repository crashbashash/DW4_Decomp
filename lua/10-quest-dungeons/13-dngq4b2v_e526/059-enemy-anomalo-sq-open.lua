-- ded_e_anomalo.lua
-- Runs when the boss Anomalocarimon dies, unless all players have 0 HP: plays the victory scene with a message chosen
-- by the players' remaining HP, then opens doors 8 and 9. Sets flag 130, which keeps the scene before the boss from
-- coming again, and flag 387 (the middle of the quest Captive Dungeon), which is cleared when the party is beaten; no
-- script of this stage asks for it.
local playerIndex
-- The HP of all players together. If it is 0 the party has died too, and there is no victory.
local total = 0
for playerIndex2 = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex2) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex2, 0)
    end
end
if total == 0 then
    return
end
be:sd("MODELCTRL", nil, -1, "OFCTRL")
-- Victory scene: the boss and the four players are put at fixed places in front of the camera.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "sbossafter")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("MODELCTRL", "e_anomalo", 0, "MOVETRANS", "V<140,10,-1200>/V<0,0,0>")
be:DMsetSD("PLAYER", nil, 0, "MOVETRANS", "V<140,10,-1130>/V<0,180,0>")
be:DMsetSD("PLAYER", nil, 1, "MOVETRANS", "V<130,10,-1130>/V<0,180,0>")
be:DMsetSD("PLAYER", nil, 2, "MOVETRANS", "V<170,10,-1140>/V<0,180,0>")
be:DMsetSD("PLAYER", nil, 3, "MOVETRANS", "V<110,10,-1140>/V<0,180,0>")
-- Player 1 walks up, the victory music starts, and then all players cheer.
be:DMsetSD("PLAYER", nil, 0, "SQ_DEMOWALK", 200)
be:DMsetSD("SOUND", nil, -1, "PLAY", "BT_WIN03", 270)
be:DMsetSD("PLAYER", nil, 0, "SQ_DEMOWAIT", 305)
-- The model g_000boost1 is made to vanish. What it is in the game is not known.
be:DMsetSD("MODELCTRL", "g_000boost1", -1, "SQ_DDMG", 305)
be:DMsetSD("PLAYER", nil, -1, "SQ_ENJOY", 310)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
-- Wait until player 1 has finished cheering, then hide the players' displays and open the message window.
be:DMchkSD("PLAYER", be:SYSgetPlayerName(0), 0, "ISSEQNAME", "SQ_ENJOY", "!=0")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/CLR")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/CLR")
be:DMsetSD("MODELCTRL", "i_messwn", 0, "GENERATE", "SQ_OPEN")
be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "TALKFONT01/font00/CENTER")
-- Globals about the open message; nothing further down in this file reads them.
g_talk = "mess"
g_page = 0
g_messPlayerNo = 0
-- What share of their full HP the players have left, all together, in percent.
local total2 = 0
local total3 = 0
for playerIndex2 = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex2) == 1 then
        total2 = total2 + be:SYSctlPlayer("HP", "GETHP", playerIndex2, 0)
        total3 = total3 + be:SYSctlPlayer("HP", "GETMHP", playerIndex2, 0)
    end
end
local local_4 = total2 * 100 / total3
-- playerIndex never gets a value here, so whose HP is compared with 1 is not certain.
if be:SYSctlPlayer("HP", "GETHP", playerIndex, 0) == 1 then
    -- Flags 563 to 566 keep the result: 566 HP of 1, 563 below 80 percent, 564 below 100, 565 full HP.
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
-- The first page is always the same; the second depends on the result.
funcOneMessage(mswk61069)
-- 566 is asked first, then 565 and 564. 563 is never asked for: its message is the one left over.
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
-- The camera shows doors 8 and 9 opening; their invisible walls become passable shortly after.
be:DMsetSD("CAMERA", nil, -1, "SETDEMOCAMERA", "sbossdoor")
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "==0")
be:DMsetSD("MODELCTRL", "g_d2door", 8, "SQ_SWON", 20)
be:DMsetSD("HITLANDMODEL", "doorwall09", 0, "OFFHIT", 35)
be:DMsetSD("MODELCTRL", "g_d2door", 9, "SQ_SWON", 20)
be:DMsetSD("HITLANDMODEL", "doorwall10", 0, "OFFHIT", 35)
be:DMchkSD("CAMERA", nil, -1, "ISDEMOCAMERA", "!=0")
-- Back to the usual camera; everybody can act again and the quest's music returns.
be:DMsetSD("CAMERA", nil, -1, "SETBOXCAMERA")
be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
be:DMsetSD("SOUND", nil, -1, "PLAY", "QS_THEME", 60)
be:DMrun()
-- Set at once, while the scene is still playing. 130: the boss is beaten.
be:FLGset(130, 1)
be:FLGset(387, 1)
