-- n_digilfm_07.lua
-- Talk of Digi-Elf 7, who has the quest Trader Hall. Once Prince Mamemon has been given enough Key Chains, he offers
-- the quest to somebody playing alone, or asks whether to stop it. After the middle of the quest (flag 388) he runs
-- treasure05.lua for the reward and sets flag 419 (quest completion). Once Death Valley's boss is beaten (flag 3) he
-- only laments.

-- Flags 931, 932, 933 say which difficulty is played: normal, hard, very hard. Each has its own block of talks below.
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
-- Flag 935: somebody is playing alone.
be:FLGset(935, 0)
if be:SYSgetPlayerNinzu() == 1 then
    be:FLGset(935, 1)
end
-- Normal. Flag 93: this Digi-Elf is in the lobby. Flag 396: keychain.lua has given a certain reward for Key Chains.
-- Still off: he hints at that trade.
if be:FLGisOn(931) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(396) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10525 = "TALKFONT02/font00/I<344>"
        funcOneMessage(mswk10525)
        mswk10526 = "TALKFONT02/font00/I<345>"
        funcOneMessage(mswk10526)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Playing alone, trade done, quest neither finished (419) nor at its middle (388): the invitation to the Item Trade
-- Fair.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(396) == 1 and be:FLGisOn(935) == 1 and be:FLGisOn(419) == 0 and be:FLGisOn(388) == 0 and be:FLGisOn(3) == 0 then
    -- Flag 409: some quest is in progress. With none, bML01025.lua offers this one; yes runs quest05.lua, which
    -- starts it.
    if be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10527 = "TALKFONT02/font00/I<346>"
        funcOneMessage(mswk10527)
        mswk10528 = "TALKFONT02/font00/I<347>"
        funcOneMessage(mswk10528)
        be:DMsetLua("bML01025.lua")
        be:DMrun()
    -- Another quest is in progress, not Trader Hall (flag 380): bML01026.lua shows two more pages before it offers
    -- this one.
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(380) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10529 = "TALKFONT02/font00/I<346>"
        funcOneMessage(mswk10529)
        mswk10530 = "TALKFONT02/font00/I<347>"
        funcOneMessage(mswk10530)
        be:DMsetLua("bML01026.lua")
        be:DMrun()
    -- Trader Hall is already under way: he tells the way there, and bML01027.lua asks whether to stop it
    -- (quest05stop.lua).
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(380) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10531 = "TALKFONT02/font00/I<348>"
        funcOneMessage(mswk10531)
        be:DMsetLua("bML01027.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The quest is finished: only thanks.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(396) == 1 and be:FLGisOn(419) == 1 and be:FLGisOn(388) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10532 = "TALKFONT02/font00/I<349>"
        funcOneMessage(mswk10532)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Back from the quest, with any number of players: treasure05.lua swaps a weapon or armor for an improved copy.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(396) == 1 and be:FLGisOn(419) == 0 and be:FLGisOn(388) == 1 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10533 = "TALKFONT02/font00/I<350>"
        funcOneMessage(mswk10533)
        be:DMsetLua("treasure05.lua")
        be:DMrun()
        -- Set at once, while the scene still plays; treasure05.lua, which runs later in it, can clear flag 419 again.
        be:FLGset(419, 1)
        -- No script of this stage asks for flag 0. Why it is cleared three times is not known; once would do the
        -- same.
        be:FLGset(0, 0)
        be:FLGset(0, 0)
        be:FLGset(0, 0)
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Several are playing: he asks the player to come back alone.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(396) == 1 and be:FLGisOn(935) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10534 = "TALKFONT02/font00/I<351>"
        funcOneMessage(mswk10534)
        mswk10535 = "TALKFONT02/font00/I<352>"
        funcOneMessage(mswk10535)
        mswk10536 = "TALKFONT02/font00/I<353>"
        funcOneMessage(mswk10536)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Hard: the same talks again, with flag 399 for the Key Chain trade instead of 396.
elseif be:FLGisOn(932) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(399) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10537 = "TALKFONT02/font00/I<344>"
        funcOneMessage(mswk10537)
        mswk10538 = "TALKFONT02/font00/I<345>"
        funcOneMessage(mswk10538)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(399) == 1 and be:FLGisOn(935) == 1 and be:FLGisOn(419) == 0 and be:FLGisOn(388) == 0 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10539 = "TALKFONT02/font00/I<346>"
        funcOneMessage(mswk10539)
        mswk10540 = "TALKFONT02/font00/I<347>"
        funcOneMessage(mswk10540)
        be:DMsetLua("bML01025.lua")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(380) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10541 = "TALKFONT02/font00/I<346>"
        funcOneMessage(mswk10541)
        mswk10542 = "TALKFONT02/font00/I<347>"
        funcOneMessage(mswk10542)
        be:DMsetLua("bML01026.lua")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(380) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10543 = "TALKFONT02/font00/I<348>"
        funcOneMessage(mswk10543)
        be:DMsetLua("bML01027.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(399) == 1 and be:FLGisOn(419) == 1 and be:FLGisOn(388) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10544 = "TALKFONT02/font00/I<349>"
        funcOneMessage(mswk10544)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(399) == 1 and be:FLGisOn(419) == 0 and be:FLGisOn(388) == 1 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10545 = "TALKFONT02/font00/I<350>"
        funcOneMessage(mswk10545)
        be:DMsetLua("treasure05.lua")
        be:DMrun()
        be:FLGset(419, 1)
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(399) == 1 and be:FLGisOn(935) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10546 = "TALKFONT02/font00/I<351>"
        funcOneMessage(mswk10546)
        mswk10547 = "TALKFONT02/font00/I<352>"
        funcOneMessage(mswk10547)
        mswk10548 = "TALKFONT02/font00/I<353>"
        funcOneMessage(mswk10548)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Very hard: the same talks again, with flag 402 for the Key Chain trade.
elseif be:FLGisOn(933) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(402) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10549 = "TALKFONT02/font00/I<344>"
        funcOneMessage(mswk10549)
        mswk10550 = "TALKFONT02/font00/I<345>"
        funcOneMessage(mswk10550)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(402) == 1 and be:FLGisOn(935) == 1 and be:FLGisOn(419) == 0 and be:FLGisOn(388) == 0 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10551 = "TALKFONT02/font00/I<346>"
        funcOneMessage(mswk10551)
        mswk10552 = "TALKFONT02/font00/I<347>"
        funcOneMessage(mswk10552)
        be:DMsetLua("bML01025.lua")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(380) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10553 = "TALKFONT02/font00/I<346>"
        funcOneMessage(mswk10553)
        mswk10554 = "TALKFONT02/font00/I<347>"
        funcOneMessage(mswk10554)
        be:DMsetLua("bML01026.lua")
        be:DMrun()
    elseif be:FLGisOn(409) == 1 and be:FLGisOn(380) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10555 = "TALKFONT02/font00/I<348>"
        funcOneMessage(mswk10555)
        be:DMsetLua("bML01027.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(402) == 1 and be:FLGisOn(419) == 1 and be:FLGisOn(388) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        -- The thanks have a text of their own on very hard, with nearly the same words.
        mswk10556 = "TALKFONT02/font00/I<354>"
        funcOneMessage(mswk10556)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(402) == 1 and be:FLGisOn(419) == 0 and be:FLGisOn(388) == 1 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10557 = "TALKFONT02/font00/I<350>"
        funcOneMessage(mswk10557)
        be:DMsetLua("treasure05.lua")
        be:DMrun()
        be:FLGset(419, 1)
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(93) == 1 and be:FLGisOn(402) == 1 and be:FLGisOn(935) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10558 = "TALKFONT02/font00/I<351>"
        funcOneMessage(mswk10558)
        mswk10559 = "TALKFONT02/font00/I<352>"
        funcOneMessage(mswk10559)
        mswk10560 = "TALKFONT02/font00/I<353>"
        funcOneMessage(mswk10560)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Any difficulty, Death Valley's boss beaten: he fears the end of the Digital World. The quest is no longer to be
-- had.
elseif be:FLGisOn(3) == 1 and be:FLGisOn(93) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10561 = "TALKFONT02/font00/I<355>"
        funcOneMessage(mswk10561)
        mswk10562 = "TALKFONT02/font00/I<356>"
        funcOneMessage(mswk10562)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
