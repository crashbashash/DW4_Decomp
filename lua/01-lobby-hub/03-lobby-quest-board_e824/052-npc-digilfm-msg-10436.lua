-- n_digilfm_00.lua
-- Talk with the Digi-Elf who saves the game (n_digilfm, copy 0), started when a player hits him. After a longer
-- greeting the first time and a short one later, bML01002.lua offers two answers: the first leads to the save shop,
-- stage stagIS12, the second ends the talk.

-- During the lessons at the beginning (flag 1) the first greeting is remembered in flag 24, which is saved.
if be:FLGisOn(1) == 1 then
    if be:FLGisOn(24) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10436 = "TALKFONT02/font00/I<263>"
        funcOneMessage(mswk10436)
        mswk10437 = "TALKFONT02/font00/I<264>"
        funcOneMessage(mswk10437)
        -- Asks for the answer: go to the save shop or end the talk. The talk window stays open for it.
        be:DMsetLua("bML01002.lua")
        be:DMrun()
        be:FLGset(24, 1)
    elseif be:FLGisOn(24) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10438 = "TALKFONT02/font00/I<265>"
        funcOneMessage(mswk10438)
        be:DMsetLua("bML01002.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- After the lessons only the global g_lFLG00 remembers it, so the long greeting returns on each new visit to the
-- lobby.
elseif be:FLGisOn(1) == 0 then
    if g_lFLG00 ~= 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10439 = "TALKFONT02/font00/I<263>"
        funcOneMessage(mswk10439)
        mswk10440 = "TALKFONT02/font00/I<264>"
        funcOneMessage(mswk10440)
        be:DMsetLua("bML01002.lua")
        be:DMrun()
        g_lFLG00 = 1
    elseif g_lFLG00 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10441 = "TALKFONT02/font00/I<265>"
        funcOneMessage(mswk10441)
        be:DMsetLua("bML01002.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
