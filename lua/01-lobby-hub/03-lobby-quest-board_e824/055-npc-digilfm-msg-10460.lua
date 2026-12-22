-- n_digilfm_03.lua
-- Talk of the n_digilfm copy 3 in the lobby: the lines change with the story chapter, flags 1 to 6 and 86, and in the
-- Death Valley chapter also with flag 20 (Leomon is free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10460 = "TALKFONT02/font00/I<279>"
        funcOneMessage(mswk10460)
        mswk10461 = "TALKFONT02/font00/I<280>"
        funcOneMessage(mswk10461)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10462 = "TALKFONT02/font00/I<281>"
        funcOneMessage(mswk10462)
        mswk10463 = "TALKFONT02/font00/I<282>"
        funcOneMessage(mswk10463)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10464 = "TALKFONT02/font00/I<283>"
        funcOneMessage(mswk10464)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10465 = "TALKFONT02/font00/I<284>"
        funcOneMessage(mswk10465)
        mswk10466 = "TALKFONT02/font00/I<285>"
        funcOneMessage(mswk10466)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10467 = "TALKFONT02/font00/I<286>"
        funcOneMessage(mswk10467)
        mswk10468 = "TALKFONT02/font00/I<287>"
        funcOneMessage(mswk10468)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10469 = "TALKFONT02/font00/I<288>"
        funcOneMessage(mswk10469)
        mswk10470 = "TALKFONT02/font00/I<289>"
        funcOneMessage(mswk10470)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10471 = "TALKFONT02/font00/I<290>"
        funcOneMessage(mswk10471)
        mswk10472 = "TALKFONT02/font00/I<291>"
        funcOneMessage(mswk10472)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10473 = "TALKFONT02/font00/I<292>"
        funcOneMessage(mswk10473)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
