-- n_digilff_00.lua
-- Talk with a female Digi-Elf in the lobby: her lines change with the story chapter (flags 1 to 6 and 86), and during
-- Death Valley also with flag 20 (Leomon is free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10020 = "TALKFONT02/font00/I<372>"
        funcOneMessage(mswk10020)
        mswk10021 = "TALKFONT02/font00/I<373>"
        funcOneMessage(mswk10021)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10022 = "TALKFONT02/font00/I<374>"
        funcOneMessage(mswk10022)
        mswk10023 = "TALKFONT02/font00/I<375>"
        funcOneMessage(mswk10023)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10024 = "TALKFONT02/font00/I<376>"
        funcOneMessage(mswk10024)
        mswk10025 = "TALKFONT02/font00/I<377>"
        funcOneMessage(mswk10025)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10026 = "TALKFONT02/font00/I<378>"
        funcOneMessage(mswk10026)
        mswk10027 = "TALKFONT02/font00/I<379>"
        funcOneMessage(mswk10027)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10028 = "TALKFONT02/font00/I<380>"
        funcOneMessage(mswk10028)
        mswk10029 = "TALKFONT02/font00/I<381>"
        funcOneMessage(mswk10029)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10030 = "TALKFONT02/font00/I<382>"
        funcOneMessage(mswk10030)
        mswk10031 = "TALKFONT02/font00/I<383>"
        funcOneMessage(mswk10031)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10032 = "TALKFONT02/font00/I<384>"
        funcOneMessage(mswk10032)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10033 = "TALKFONT02/font00/I<385>"
        funcOneMessage(mswk10033)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
