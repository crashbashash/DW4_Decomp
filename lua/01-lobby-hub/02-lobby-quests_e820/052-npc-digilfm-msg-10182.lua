-- n_digilfm_02.lua
-- Talk with the Digi-Elf who gives the quest Undead Yard (copy 2 of n_digilfm), started when a player hits him. By
-- difficulty, player 1 needs 2, 5 or 8 Digimon forms, and only player 1 can take, swap or stop the quest. Once flag
-- 385 (the middle of the quest) is on, player 1 gets the reward through treasure02 and flag 416 (reward talk done) is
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
-- Flags 922 to 924: player 1 (number 0) has at least 2, 5, 8 of the 16 forms. Each difficulty below asks for one of
-- them.
be:FLGset(922, 0)
-- Each call answers 1 when player 1 has that form, so the sum is the number of his forms.
if be:SYSisGetShinkaDigimon(0, 0) + be:SYSisGetShinkaDigimon(0, 1) + be:SYSisGetShinkaDigimon(0, 2) + be:SYSisGetShinkaDigimon(0, 3) + be:SYSisGetShinkaDigimon(0, 4) + be:SYSisGetShinkaDigimon(0, 5) + be:SYSisGetShinkaDigimon(0, 6) + be:SYSisGetShinkaDigimon(0, 7) + be:SYSisGetShinkaDigimon(0, 8) + be:SYSisGetShinkaDigimon(0, 9) + be:SYSisGetShinkaDigimon(0, 10) + be:SYSisGetShinkaDigimon(0, 11) + be:SYSisGetShinkaDigimon(0, 12) + be:SYSisGetShinkaDigimon(0, 13) + be:SYSisGetShinkaDigimon(0, 14) + be:SYSisGetShinkaDigimon(0, 15) >= 2 then
    be:FLGset(922, 1)
end
be:FLGset(923, 0)
if be:SYSisGetShinkaDigimon(0, 0) + be:SYSisGetShinkaDigimon(0, 1) + be:SYSisGetShinkaDigimon(0, 2) + be:SYSisGetShinkaDigimon(0, 3) + be:SYSisGetShinkaDigimon(0, 4) + be:SYSisGetShinkaDigimon(0, 5) + be:SYSisGetShinkaDigimon(0, 6) + be:SYSisGetShinkaDigimon(0, 7) + be:SYSisGetShinkaDigimon(0, 8) + be:SYSisGetShinkaDigimon(0, 9) + be:SYSisGetShinkaDigimon(0, 10) + be:SYSisGetShinkaDigimon(0, 11) + be:SYSisGetShinkaDigimon(0, 12) + be:SYSisGetShinkaDigimon(0, 13) + be:SYSisGetShinkaDigimon(0, 14) + be:SYSisGetShinkaDigimon(0, 15) >= 5 then
    be:FLGset(923, 1)
end
be:FLGset(924, 0)
if be:SYSisGetShinkaDigimon(0, 0) + be:SYSisGetShinkaDigimon(0, 1) + be:SYSisGetShinkaDigimon(0, 2) + be:SYSisGetShinkaDigimon(0, 3) + be:SYSisGetShinkaDigimon(0, 4) + be:SYSisGetShinkaDigimon(0, 5) + be:SYSisGetShinkaDigimon(0, 6) + be:SYSisGetShinkaDigimon(0, 7) + be:SYSisGetShinkaDigimon(0, 8) + be:SYSisGetShinkaDigimon(0, 9) + be:SYSisGetShinkaDigimon(0, 10) + be:SYSisGetShinkaDigimon(0, 11) + be:SYSisGetShinkaDigimon(0, 12) + be:SYSisGetShinkaDigimon(0, 13) + be:SYSisGetShinkaDigimon(0, 14) + be:SYSisGetShinkaDigimon(0, 15) >= 8 then
    be:FLGset(924, 1)
end
-- Flag 934: the one who talks is player 1, whom the texts call the team leader.
be:FLGset(934, 0)
if g_messPlayerNo == 0 then
    be:FLGset(934, 1)
end
-- Normal difficulty, too few forms: he only hints that he admires Digimon with several forms. Flag 90 (a valley
-- event) is what puts him in the lobby; flag 3 means Death Valley's boss is beaten.
if be:FLGisOn(931) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(922) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10182 = "TALKFONT02/font00/I<196>"
        funcOneMessage(mswk10182)
        mswk10183 = "TALKFONT02/font00/I<197>"
        funcOneMessage(mswk10183)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        -- Developers' warning that a case of the talk is missing; the finished game shows nothing.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Enough forms, quest neither at its middle (385) nor already rewarded (416): he offers it or asks about it.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(922) == 1 and be:FLGisOn(416) == 0 and be:FLGisOn(385) == 0 and be:FLGisOn(3) == 0 then
    -- Flag 409 (a quest is in progress) is off: he asks to have the dungeon cleared of bad Digimon, and bML01016 lets
    -- the player accept (quest02) or decline.
    if be:FLGisOn(934) == 1 and be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10184 = "TALKFONT02/font00/I<198>"
        funcOneMessage(mswk10184)
        mswk10185 = "TALKFONT02/font00/I<199>"
        funcOneMessage(mswk10185)
        mswk10186 = "TALKFONT02/font00/I<200>"
        funcOneMessage(mswk10186)
        mswk10187 = "TALKFONT02/font00/I<201>"
        funcOneMessage(mswk10187)
        be:DMsetLua("bML01016.lua")
        be:DMrun()
    -- Another quest is in progress, not this one (377 is Undead Yard under way): same request, but bML01017 adds two
    -- lines and offers to start this one in its place.
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(377) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10188 = "TALKFONT02/font00/I<198>"
        funcOneMessage(mswk10188)
        mswk10189 = "TALKFONT02/font00/I<199>"
        funcOneMessage(mswk10189)
        mswk10190 = "TALKFONT02/font00/I<200>"
        funcOneMessage(mswk10190)
        mswk10191 = "TALKFONT02/font00/I<201>"
        funcOneMessage(mswk10191)
        be:DMsetLua("bML01017.lua")
        be:DMrun()
    -- This quest is already under way: bML01018 asks whether to stop it.
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(377) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10192 = "TALKFONT02/font00/I<202>"
        funcOneMessage(mswk10192)
        mswk10193 = "TALKFONT02/font00/I<203>"
        funcOneMessage(mswk10193)
        be:DMsetLua("bML01018.lua")
        be:DMrun()
    -- Any player but player 1 is told that he wants to talk with the team leader.
    elseif be:FLGisOn(934) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10194 = "TALKFONT02/font00/I<204>"
        funcOneMessage(mswk10194)
        mswk10195 = "TALKFONT02/font00/I<205>"
        funcOneMessage(mswk10195)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 416 is on, so the reward was already given: he only thanks. The treasure scripts of the four quests can clear
-- 416 again.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(922) == 1 and be:FLGisOn(416) == 1 and be:FLGisOn(385) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10196 = "TALKFONT02/font00/I<206>"
        funcOneMessage(mswk10196)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 385 is on, the quest has been carried out: time for the reward.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(922) == 1 and be:FLGisOn(416) == 0 and be:FLGisOn(385) == 1 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10197 = "TALKFONT02/font00/I<207>"
        funcOneMessage(mswk10197)
        -- treasure02 ends the quest and pays the reward by difficulty and by the percentage reached.
        be:DMsetLua("treasure02.lua")
        be:DMrun()
        be:FLGset(416, 1)
        -- Flag 0 is cleared three times, to no further effect; the hard and very hard branches do not do it. No
        -- script of this stage asks for flag 0.
        be:FLGset(0, 0)
        be:FLGset(0, 0)
        be:FLGset(0, 0)
    -- Another player asks about the finished quest: he would rather ask the team leader.
    elseif be:FLGisOn(934) == 0 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10198 = "TALKFONT02/font00/I<208>"
        funcOneMessage(mswk10198)
        mswk10199 = "TALKFONT02/font00/I<209>"
        funcOneMessage(mswk10199)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The same talk for hard difficulty, with 5 forms (flag 923).
elseif be:FLGisOn(932) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(923) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10200 = "TALKFONT02/font00/I<196>"
        funcOneMessage(mswk10200)
        mswk10201 = "TALKFONT02/font00/I<197>"
        funcOneMessage(mswk10201)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(923) == 1 and be:FLGisOn(416) == 0 and be:FLGisOn(385) == 0 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10202 = "TALKFONT02/font00/I<204>"
        funcOneMessage(mswk10202)
        mswk10203 = "TALKFONT02/font00/I<205>"
        funcOneMessage(mswk10203)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10204 = "TALKFONT02/font00/I<198>"
        funcOneMessage(mswk10204)
        mswk10205 = "TALKFONT02/font00/I<199>"
        funcOneMessage(mswk10205)
        mswk10206 = "TALKFONT02/font00/I<200>"
        funcOneMessage(mswk10206)
        mswk10207 = "TALKFONT02/font00/I<201>"
        funcOneMessage(mswk10207)
        be:DMsetLua("bML01016.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(377) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10208 = "TALKFONT02/font00/I<198>"
        funcOneMessage(mswk10208)
        mswk10209 = "TALKFONT02/font00/I<199>"
        funcOneMessage(mswk10209)
        mswk10210 = "TALKFONT02/font00/I<200>"
        funcOneMessage(mswk10210)
        mswk10211 = "TALKFONT02/font00/I<201>"
        funcOneMessage(mswk10211)
        be:DMsetLua("bML01017.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(377) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10212 = "TALKFONT02/font00/I<202>"
        funcOneMessage(mswk10212)
        mswk10213 = "TALKFONT02/font00/I<203>"
        funcOneMessage(mswk10213)
        be:DMsetLua("bML01018.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(923) == 1 and be:FLGisOn(416) == 1 and be:FLGisOn(385) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10214 = "TALKFONT02/font00/I<206>"
        funcOneMessage(mswk10214)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(923) == 1 and be:FLGisOn(416) == 0 and be:FLGisOn(385) == 1 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10215 = "TALKFONT02/font00/I<207>"
        funcOneMessage(mswk10215)
        be:DMsetLua("treasure02.lua")
        be:DMrun()
        be:FLGset(416, 1)
    elseif be:FLGisOn(934) == 0 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10216 = "TALKFONT02/font00/I<208>"
        funcOneMessage(mswk10216)
        mswk10217 = "TALKFONT02/font00/I<209>"
        funcOneMessage(mswk10217)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The same talk for very hard difficulty, with 8 forms (flag 924).
elseif be:FLGisOn(933) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(924) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10218 = "TALKFONT02/font00/I<196>"
        funcOneMessage(mswk10218)
        mswk10219 = "TALKFONT02/font00/I<197>"
        funcOneMessage(mswk10219)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(924) == 1 and be:FLGisOn(416) == 0 and be:FLGisOn(385) == 0 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10220 = "TALKFONT02/font00/I<204>"
        funcOneMessage(mswk10220)
        mswk10221 = "TALKFONT02/font00/I<205>"
        funcOneMessage(mswk10221)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10222 = "TALKFONT02/font00/I<198>"
        funcOneMessage(mswk10222)
        mswk10223 = "TALKFONT02/font00/I<199>"
        funcOneMessage(mswk10223)
        mswk10224 = "TALKFONT02/font00/I<200>"
        funcOneMessage(mswk10224)
        mswk10225 = "TALKFONT02/font00/I<201>"
        funcOneMessage(mswk10225)
        be:DMsetLua("bML01016.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(377) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10226 = "TALKFONT02/font00/I<198>"
        funcOneMessage(mswk10226)
        mswk10227 = "TALKFONT02/font00/I<199>"
        funcOneMessage(mswk10227)
        mswk10228 = "TALKFONT02/font00/I<200>"
        funcOneMessage(mswk10228)
        mswk10229 = "TALKFONT02/font00/I<201>"
        funcOneMessage(mswk10229)
        be:DMsetLua("bML01017.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(377) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10230 = "TALKFONT02/font00/I<202>"
        funcOneMessage(mswk10230)
        mswk10231 = "TALKFONT02/font00/I<203>"
        funcOneMessage(mswk10231)
        be:DMsetLua("bML01018.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(924) == 1 and be:FLGisOn(416) == 1 and be:FLGisOn(385) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10232 = "TALKFONT02/font00/I<206>"
        funcOneMessage(mswk10232)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(90) == 1 and be:FLGisOn(924) == 1 and be:FLGisOn(416) == 0 and be:FLGisOn(385) == 1 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10233 = "TALKFONT02/font00/I<207>"
        funcOneMessage(mswk10233)
        be:DMsetLua("treasure02.lua")
        be:DMrun()
        be:FLGset(416, 1)
    elseif be:FLGisOn(934) == 0 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10234 = "TALKFONT02/font00/I<208>"
        funcOneMessage(mswk10234)
        mswk10235 = "TALKFONT02/font00/I<209>"
        funcOneMessage(mswk10235)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- After Death Valley's boss is beaten, at any difficulty: he gives no quest and despairs that the X Virus is back.
elseif be:FLGisOn(3) == 1 and be:FLGisOn(90) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10236 = "TALKFONT02/font00/I<210>"
        funcOneMessage(mswk10236)
        mswk10237 = "TALKFONT02/font00/I<211>"
        funcOneMessage(mswk10237)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
