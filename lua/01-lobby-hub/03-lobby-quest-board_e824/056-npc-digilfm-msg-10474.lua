-- n_digilfm_04.lua
-- Talk of the n_digilfm copy 4 in the lobby: the lines change with the story chapter, flags 1 to 6 and 86, and in the
-- Death Valley chapter also with flag 20 (Leomon is free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10474 = "TALKFONT02/font00/I<293>"
        funcOneMessage(mswk10474)
        mswk10475 = "TALKFONT02/font00/I<294>"
        funcOneMessage(mswk10475)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10476 = "TALKFONT02/font00/I<295>"
        funcOneMessage(mswk10476)
        mswk10477 = "TALKFONT02/font00/I<296>"
        funcOneMessage(mswk10477)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10478 = "TALKFONT02/font00/I<297>"
        funcOneMessage(mswk10478)
        mswk10479 = "TALKFONT02/font00/I<298>"
        funcOneMessage(mswk10479)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10480 = "TALKFONT02/font00/I<299>"
        funcOneMessage(mswk10480)
        mswk10481 = "TALKFONT02/font00/I<300>"
        funcOneMessage(mswk10481)
        mswk10482 = "TALKFONT02/font00/I<301>"
        funcOneMessage(mswk10482)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10483 = "TALKFONT02/font00/I<302>"
        funcOneMessage(mswk10483)
        mswk10484 = "TALKFONT02/font00/I<303>"
        funcOneMessage(mswk10484)
        mswk10485 = "TALKFONT02/font00/I<304>"
        funcOneMessage(mswk10485)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10486 = "TALKFONT02/font00/I<305>"
        funcOneMessage(mswk10486)
        mswk10487 = "TALKFONT02/font00/I<306>"
        funcOneMessage(mswk10487)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10488 = "TALKFONT02/font00/I<307>"
        funcOneMessage(mswk10488)
        mswk10489 = "TALKFONT02/font00/I<308>"
        funcOneMessage(mswk10489)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10490 = "TALKFONT02/font00/I<309>"
        funcOneMessage(mswk10490)
        mswk10491 = "TALKFONT02/font00/I<310>"
        funcOneMessage(mswk10491)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
