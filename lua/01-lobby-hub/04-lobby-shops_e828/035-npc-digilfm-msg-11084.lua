-- n_digilfm_01.lua
-- Talk with the Digi-Elf of the chip shop. During flag 1 (chapter: the lessons at the beginning) he only talks and
-- sets flag 28 (shop NPC dialogue); after the lessons he offers the shop, with a shorter greeting from the second
-- talk of a visit on.
if be:FLGisOn(1) == 1 then
    if be:FLGisOn(28) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11084 = "TALKFONT02/font00/I<159>"
        funcOneMessage(mswk11084)
        mswk11085 = "TALKFONT02/font00/I<160>"
        funcOneMessage(mswk11085)
        mswk11086 = "TALKFONT02/font00/I<161>"
        funcOneMessage(mswk11086)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(28, 1)
    elseif be:FLGisOn(28) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11087 = "TALKFONT02/font00/I<162>"
        funcOneMessage(mswk11087)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(1) == 0 then
    if g_lFLG04 ~= 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11088 = "TALKFONT02/font00/I<159>"
        funcOneMessage(mswk11088)
        mswk11089 = "TALKFONT02/font00/I<163>"
        funcOneMessage(mswk11089)
        be:DMsetLua("bML01011.lua")
        be:DMrun()
        g_lFLG04 = 1
    elseif g_lFLG04 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk11090 = "TALKFONT02/font00/I<164>"
        funcOneMessage(mswk11090)
        be:DMsetLua("bML01011.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
