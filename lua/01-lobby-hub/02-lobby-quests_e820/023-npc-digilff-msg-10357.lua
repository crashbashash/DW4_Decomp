-- n_digilff_01.lua
-- Talk of the second Digi-Elf (copy 1) in the lobby, with different lines for each story chapter. While Death Valley
-- is open and flag 20 (Leomon is free, Goblin Fortress is done) is still off, the talk also sets flag 0.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10357 = "TALKFONT02/font00/I<116>"
        funcOneMessage(mswk10357)
        mswk10358 = "TALKFONT02/font00/I<117>"
        funcOneMessage(mswk10358)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10359 = "TALKFONT02/font00/I<118>"
        funcOneMessage(mswk10359)
        mswk10360 = "TALKFONT02/font00/I<119>"
        funcOneMessage(mswk10360)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10361 = "TALKFONT02/font00/I<120>"
        funcOneMessage(mswk10361)
        mswk10362 = "TALKFONT02/font00/I<121>"
        funcOneMessage(mswk10362)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10363 = "TALKFONT02/font00/I<122>"
        funcOneMessage(mswk10363)
        mswk10364 = "TALKFONT02/font00/I<123>"
        funcOneMessage(mswk10364)
        mswk10365 = "TALKFONT02/font00/I<124>"
        funcOneMessage(mswk10365)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10366 = "TALKFONT02/font00/I<125>"
        funcOneMessage(mswk10366)
        mswk10367 = "TALKFONT02/font00/I<126>"
        funcOneMessage(mswk10367)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10368 = "TALKFONT02/font00/I<127>"
        funcOneMessage(mswk10368)
        mswk10369 = "TALKFONT02/font00/I<128>"
        funcOneMessage(mswk10369)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10370 = "TALKFONT02/font00/I<129>"
        funcOneMessage(mswk10370)
        mswk10371 = "TALKFONT02/font00/I<130>"
        funcOneMessage(mswk10371)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10372 = "TALKFONT02/font00/I<131>"
        funcOneMessage(mswk10372)
        mswk10373 = "TALKFONT02/font00/I<132>"
        funcOneMessage(mswk10373)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
