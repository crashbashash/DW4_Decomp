-- n_digilfm_03.lua
-- Talk with the Digi-Elf who gives the quest Forbidden Shrine, called when a player talks to copy 3 of n_digilfm. The
-- quest is offered only to somebody playing alone and after flag 68 (BelialVamdemon defeated). Once flag 386 (middle
-- of the quest) is on, the talk leads to the reward scene and sets flag 417 (reward given).

-- Flags 931, 932, 933 stand for the difficulty normal, hard, very hard. They are worked out anew at each talk.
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
-- Flag 935: only one player is in the game.
be:FLGset(935, 0)
if be:SYSgetPlayerNinzu() == 1 then
    be:FLGset(935, 1)
end
-- Normal difficulty from here on. Flag 91 on: this Digi-Elf stands in the lobby. Flag 68 off: BelialVamdemon is not
-- beaten yet, so he sends the player away. Flag 3: Death Valley's boss is beaten.
if be:FLGisOn(931) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10238 = "TALKFONT02/font00/I<212>"
        funcOneMessage(mswk10238)
        mswk10239 = "TALKFONT02/font00/I<213>"
        funcOneMessage(mswk10239)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- One player, reward not yet given (417), middle of the quest not reached (386): the quest can be taken or stopped.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(935) == 1 and be:FLGisOn(417) == 0 and be:FLGisOn(386) == 0 and be:FLGisOn(3) == 0 then
    -- Flag 409 off: no quest is in progress. bML01019 asks whether to take this one.
    if be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10240 = "TALKFONT02/font00/I<214>"
        funcOneMessage(mswk10240)
        mswk10241 = "TALKFONT02/font00/I<215>"
        funcOneMessage(mswk10241)
        be:DMsetLua("bML01019.lua")
        be:DMrun()
    -- Another quest is in progress (378 is Forbidden Shrine under way). bML01020 asks whether to start this one
    -- instead.
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(378) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10242 = "TALKFONT02/font00/I<214>"
        funcOneMessage(mswk10242)
        mswk10243 = "TALKFONT02/font00/I<215>"
        funcOneMessage(mswk10243)
        be:DMsetLua("bML01020.lua")
        be:DMrun()
    -- Forbidden Shrine itself is under way: bML01021 asks whether to stop it.
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(378) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10244 = "TALKFONT02/font00/I<216>"
        funcOneMessage(mswk10244)
        be:DMsetLua("bML01021.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The reward has been given (417): he only praises the player.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(417) == 1 and be:FLGisOn(386) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10245 = "TALKFONT02/font00/I<217>"
        funcOneMessage(mswk10245)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Back from the quest (386 on): treasure03 gives the reward. The number of players is not asked for here.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(417) == 0 and be:FLGisOn(386) == 1 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10246 = "TALKFONT02/font00/I<218>"
        funcOneMessage(mswk10246)
        be:DMsetLua("treasure03.lua")
        be:DMrun()
        be:FLGset(417, 1)
        -- Clears flag 0 three times, which has no further effect. The hard and very hard branches do not do it; the
        -- reason is not known.
        be:FLGset(0, 0)
        be:FLGset(0, 0)
        be:FLGset(0, 0)
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- More than one player: he does not want to speak of it in front of so many.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(935) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10247 = "TALKFONT02/font00/I<219>"
        funcOneMessage(mswk10247)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The same talks again for hard difficulty (932), with the same texts.
elseif be:FLGisOn(932) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10248 = "TALKFONT02/font00/I<212>"
        funcOneMessage(mswk10248)
        mswk10249 = "TALKFONT02/font00/I<213>"
        funcOneMessage(mswk10249)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(935) == 1 and be:FLGisOn(417) == 0 and be:FLGisOn(386) == 0 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10250 = "TALKFONT02/font00/I<214>"
        funcOneMessage(mswk10250)
        mswk10251 = "TALKFONT02/font00/I<215>"
        funcOneMessage(mswk10251)
        be:DMsetLua("bML01019.lua")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(378) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10252 = "TALKFONT02/font00/I<214>"
        funcOneMessage(mswk10252)
        mswk10253 = "TALKFONT02/font00/I<215>"
        funcOneMessage(mswk10253)
        be:DMsetLua("bML01020.lua")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(378) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10254 = "TALKFONT02/font00/I<216>"
        funcOneMessage(mswk10254)
        be:DMsetLua("bML01021.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(417) == 1 and be:FLGisOn(386) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10255 = "TALKFONT02/font00/I<217>"
        funcOneMessage(mswk10255)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(417) == 0 and be:FLGisOn(386) == 1 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10256 = "TALKFONT02/font00/I<218>"
        funcOneMessage(mswk10256)
        be:DMsetLua("treasure03.lua")
        be:DMrun()
        be:FLGset(417, 1)
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(935) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10257 = "TALKFONT02/font00/I<219>"
        funcOneMessage(mswk10257)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The same talks once more for very hard difficulty (933).
elseif be:FLGisOn(933) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10258 = "TALKFONT02/font00/I<212>"
        funcOneMessage(mswk10258)
        mswk10259 = "TALKFONT02/font00/I<213>"
        funcOneMessage(mswk10259)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(935) == 1 and be:FLGisOn(417) == 0 and be:FLGisOn(386) == 0 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10260 = "TALKFONT02/font00/I<214>"
        funcOneMessage(mswk10260)
        mswk10261 = "TALKFONT02/font00/I<215>"
        funcOneMessage(mswk10261)
        be:DMsetLua("bML01019.lua")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(378) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10262 = "TALKFONT02/font00/I<214>"
        funcOneMessage(mswk10262)
        mswk10263 = "TALKFONT02/font00/I<215>"
        funcOneMessage(mswk10263)
        be:DMsetLua("bML01020.lua")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(378) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10264 = "TALKFONT02/font00/I<216>"
        funcOneMessage(mswk10264)
        be:DMsetLua("bML01021.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(417) == 1 and be:FLGisOn(386) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10265 = "TALKFONT02/font00/I<217>"
        funcOneMessage(mswk10265)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(417) == 0 and be:FLGisOn(386) == 1 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10266 = "TALKFONT02/font00/I<218>"
        funcOneMessage(mswk10266)
        be:DMsetLua("treasure03.lua")
        be:DMrun()
        be:FLGset(417, 1)
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(91) == 1 and be:FLGisOn(68) == 1 and be:FLGisOn(935) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10267 = "TALKFONT02/font00/I<219>"
        funcOneMessage(mswk10267)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- After Death Valley's boss is beaten (flag 3), at any difficulty: no quest, only two pages about the X Virus.
elseif be:FLGisOn(3) == 1 and be:FLGisOn(91) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10268 = "TALKFONT02/font00/I<220>"
        funcOneMessage(mswk10268)
        mswk10269 = "TALKFONT02/font00/I<221>"
        funcOneMessage(mswk10269)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
