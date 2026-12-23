-- n_digilfm_01.lua
-- Talk with the Digi-Elf who gives the quest Barbarian Cave (copy 1 of n_digilfm), started when a player hits him. By
-- difficulty, player 1 needs level 16, 46 or 76, and only player 1 can take, swap or stop the quest. Once flag 384
-- (the middle of the quest) is on, player 1 gets the reward through treasure01 and flag 415 (reward talk done) is
-- set.

-- Flags 931 to 933 are worked out anew at each talk: 931 normal, 932 hard, 933 very hard.
be:FLGset(931, 0)
be:FLGset(932, 0)
be:FLGset(933, 0)
if be:SYSgetDifficulty() == 2 then
    be:FLGset(933, 1)
elseif be:SYSgetDifficulty() == 1 then
    be:FLGset(932, 1)
else
    be:FLGset(931, 1)
end
-- Flags 908 to 910: player 1 (number 0) has at least level 16, 46, 76. Each difficulty below asks for one of them.
be:FLGset(908, 0)
if be:SYSgetPlayerLevel(0) >= 16 then
    be:FLGset(908, 1)
end
be:FLGset(909, 0)
if be:SYSgetPlayerLevel(0) >= 46 then
    be:FLGset(909, 1)
end
be:FLGset(910, 0)
if be:SYSgetPlayerLevel(0) >= 76 then
    be:FLGset(910, 1)
end
-- Flag 934: the one who talks is player 1, whom the texts call the team leader.
be:FLGset(934, 0)
if g_messPlayerNo == 0 then
    be:FLGset(934, 1)
end
-- Normal difficulty, level too low: he asks the player to come back when stronger. Flag 89 (a valley event) is what
-- puts him in the lobby; flag 3 means Death Valley's boss is beaten.
if be:FLGisOn(931) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(908) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10126 = "TALKFONT02/font00/I<179>"
        funcOneMessage(mswk10126)
        mswk10127 = "TALKFONT02/font00/I<180>"
        funcOneMessage(mswk10127)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        -- Developers' warning that a case of the talk is missing; the finished game shows nothing.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Level reached, quest neither at its middle (384) nor already rewarded (415): he offers it or asks about it.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(908) == 1 and be:FLGisOn(415) == 0 and be:FLGisOn(384) == 0 and be:FLGisOn(3) == 0 then
    -- Flag 409 (a quest is in progress) is off: he describes the trouble in the cave, and bML01013 lets the player
    -- accept (quest01) or decline.
    if be:FLGisOn(934) == 1 and be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10128 = "TALKFONT02/font00/I<181>"
        funcOneMessage(mswk10128)
        mswk10129 = "TALKFONT02/font00/I<182>"
        funcOneMessage(mswk10129)
        mswk10130 = "TALKFONT02/font00/I<183>"
        funcOneMessage(mswk10130)
        mswk10131 = "TALKFONT02/font00/I<184>"
        funcOneMessage(mswk10131)
        be:DMsetLua("bML01013.lua")
        be:DMrun()
    -- Another quest is in progress, not this one (376 is Barbarian Cave under way): same request, but bML01014 adds
    -- two pages before the choice to start this one.
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(376) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10132 = "TALKFONT02/font00/I<181>"
        funcOneMessage(mswk10132)
        mswk10133 = "TALKFONT02/font00/I<182>"
        funcOneMessage(mswk10133)
        mswk10134 = "TALKFONT02/font00/I<183>"
        funcOneMessage(mswk10134)
        mswk10135 = "TALKFONT02/font00/I<184>"
        funcOneMessage(mswk10135)
        be:DMsetLua("bML01014.lua")
        be:DMrun()
    -- This quest is already under way: bML01015 asks whether to stop it.
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(376) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10136 = "TALKFONT02/font00/I<185>"
        funcOneMessage(mswk10136)
        mswk10137 = "TALKFONT02/font00/I<186>"
        funcOneMessage(mswk10137)
        be:DMsetLua("bML01015.lua")
        be:DMrun()
    -- Any player but player 1 is asked to fetch the team leader.
    elseif be:FLGisOn(934) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10138 = "TALKFONT02/font00/I<187>"
        funcOneMessage(mswk10138)
        mswk10139 = "TALKFONT02/font00/I<188>"
        funcOneMessage(mswk10139)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 415 is on, so the reward was already given: he only thanks. The treasure scripts of the four quests can clear
-- 415 again.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(908) == 1 and be:FLGisOn(415) == 1 and be:FLGisOn(384) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10140 = "TALKFONT02/font00/I<189>"
        funcOneMessage(mswk10140)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 384 is on, the quest has been carried out: time for the reward.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(908) == 1 and be:FLGisOn(415) == 0 and be:FLGisOn(384) == 1 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10141 = "TALKFONT02/font00/I<190>"
        funcOneMessage(mswk10141)
        -- treasure01 ends the quest, pays the reward and marks the quest done for this difficulty.
        be:DMsetLua("treasure01.lua")
        be:DMrun()
        be:FLGset(415, 1)
        -- Flag 0 is cleared three times, to no further effect; the hard and very hard branches do not do it. No
        -- script of this stage asks for flag 0.
        be:FLGset(0, 0)
        be:FLGset(0, 0)
        be:FLGset(0, 0)
    -- Another player asks about the finished quest: he wants to speak with the team leader.
    elseif be:FLGisOn(934) == 0 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10142 = "TALKFONT02/font00/I<191>"
        funcOneMessage(mswk10142)
        mswk10143 = "TALKFONT02/font00/I<192>"
        funcOneMessage(mswk10143)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The same talk for hard difficulty, with level 46 (flag 909).
elseif be:FLGisOn(932) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(909) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10144 = "TALKFONT02/font00/I<179>"
        funcOneMessage(mswk10144)
        mswk10145 = "TALKFONT02/font00/I<180>"
        funcOneMessage(mswk10145)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(909) == 1 and be:FLGisOn(415) == 0 and be:FLGisOn(384) == 0 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10146 = "TALKFONT02/font00/I<187>"
        funcOneMessage(mswk10146)
        mswk10147 = "TALKFONT02/font00/I<188>"
        funcOneMessage(mswk10147)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10148 = "TALKFONT02/font00/I<181>"
        funcOneMessage(mswk10148)
        mswk10149 = "TALKFONT02/font00/I<182>"
        funcOneMessage(mswk10149)
        mswk10150 = "TALKFONT02/font00/I<183>"
        funcOneMessage(mswk10150)
        mswk10151 = "TALKFONT02/font00/I<184>"
        funcOneMessage(mswk10151)
        be:DMsetLua("bML01013.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(376) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10152 = "TALKFONT02/font00/I<181>"
        funcOneMessage(mswk10152)
        mswk10153 = "TALKFONT02/font00/I<182>"
        funcOneMessage(mswk10153)
        mswk10154 = "TALKFONT02/font00/I<183>"
        funcOneMessage(mswk10154)
        mswk10155 = "TALKFONT02/font00/I<184>"
        funcOneMessage(mswk10155)
        be:DMsetLua("bML01014.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(376) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10156 = "TALKFONT02/font00/I<185>"
        funcOneMessage(mswk10156)
        mswk10157 = "TALKFONT02/font00/I<186>"
        funcOneMessage(mswk10157)
        be:DMsetLua("bML01015.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(909) == 1 and be:FLGisOn(415) == 1 and be:FLGisOn(384) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10158 = "TALKFONT02/font00/I<189>"
        funcOneMessage(mswk10158)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(909) == 1 and be:FLGisOn(415) == 0 and be:FLGisOn(384) == 1 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10159 = "TALKFONT02/font00/I<190>"
        funcOneMessage(mswk10159)
        be:DMsetLua("treasure01.lua")
        be:DMrun()
        be:FLGset(415, 1)
    elseif be:FLGisOn(934) == 0 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10160 = "TALKFONT02/font00/I<191>"
        funcOneMessage(mswk10160)
        mswk10161 = "TALKFONT02/font00/I<193>"
        funcOneMessage(mswk10161)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The same talk for very hard difficulty, with level 76 (flag 910).
elseif be:FLGisOn(933) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(910) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10162 = "TALKFONT02/font00/I<179>"
        funcOneMessage(mswk10162)
        mswk10163 = "TALKFONT02/font00/I<180>"
        funcOneMessage(mswk10163)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(910) == 1 and be:FLGisOn(415) == 0 and be:FLGisOn(384) == 0 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10164 = "TALKFONT02/font00/I<187>"
        funcOneMessage(mswk10164)
        mswk10165 = "TALKFONT02/font00/I<188>"
        funcOneMessage(mswk10165)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10166 = "TALKFONT02/font00/I<181>"
        funcOneMessage(mswk10166)
        mswk10167 = "TALKFONT02/font00/I<182>"
        funcOneMessage(mswk10167)
        mswk10168 = "TALKFONT02/font00/I<183>"
        funcOneMessage(mswk10168)
        mswk10169 = "TALKFONT02/font00/I<184>"
        funcOneMessage(mswk10169)
        be:DMsetLua("bML01013.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(376) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10170 = "TALKFONT02/font00/I<181>"
        funcOneMessage(mswk10170)
        mswk10171 = "TALKFONT02/font00/I<182>"
        funcOneMessage(mswk10171)
        mswk10172 = "TALKFONT02/font00/I<183>"
        funcOneMessage(mswk10172)
        mswk10173 = "TALKFONT02/font00/I<184>"
        funcOneMessage(mswk10173)
        be:DMsetLua("bML01014.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(376) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10174 = "TALKFONT02/font00/I<185>"
        funcOneMessage(mswk10174)
        mswk10175 = "TALKFONT02/font00/I<186>"
        funcOneMessage(mswk10175)
        be:DMsetLua("bML01015.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(910) == 1 and be:FLGisOn(415) == 1 and be:FLGisOn(384) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10176 = "TALKFONT02/font00/I<189>"
        funcOneMessage(mswk10176)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(89) == 1 and be:FLGisOn(910) == 1 and be:FLGisOn(415) == 0 and be:FLGisOn(384) == 1 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10177 = "TALKFONT02/font00/I<190>"
        funcOneMessage(mswk10177)
        be:DMsetLua("treasure01.lua")
        be:DMrun()
        be:FLGset(415, 1)
    elseif be:FLGisOn(934) == 0 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10178 = "TALKFONT02/font00/I<191>"
        funcOneMessage(mswk10178)
        mswk10179 = "TALKFONT02/font00/I<193>"
        funcOneMessage(mswk10179)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- After Death Valley's boss is beaten, at any difficulty: he gives no quest and is dismayed that the trouble has
-- begun again.
elseif be:FLGisOn(3) == 1 and be:FLGisOn(89) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10180 = "TALKFONT02/font00/I<194>"
        funcOneMessage(mswk10180)
        mswk10181 = "TALKFONT02/font00/I<195>"
        funcOneMessage(mswk10181)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
