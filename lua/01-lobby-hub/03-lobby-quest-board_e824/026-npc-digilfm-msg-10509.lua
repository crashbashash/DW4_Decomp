-- n_digilfm_06.lua
-- Talk with the lobby resident n_digilfm, number 6: the lines change with the story chapter (flags 1 to 6 and 86)
-- and, while Death Valley is open, with flag 20 (Leomon is free, Goblin Fortress is done). Before Leomon is free it
-- also sets flag 0.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10509 = "TALKFONT02/font00/I<328>"
        funcOneMessage(mswk10509)
        mswk10510 = "TALKFONT02/font00/I<329>"
        funcOneMessage(mswk10510)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10511 = "TALKFONT02/font00/I<330>"
        funcOneMessage(mswk10511)
        mswk10512 = "TALKFONT02/font00/I<331>"
        funcOneMessage(mswk10512)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10513 = "TALKFONT02/font00/I<332>"
        funcOneMessage(mswk10513)
        mswk10514 = "TALKFONT02/font00/I<333>"
        funcOneMessage(mswk10514)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10515 = "TALKFONT02/font00/I<334>"
        funcOneMessage(mswk10515)
        mswk10516 = "TALKFONT02/font00/I<335>"
        funcOneMessage(mswk10516)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10517 = "TALKFONT02/font00/I<336>"
        funcOneMessage(mswk10517)
        mswk10518 = "TALKFONT02/font00/I<337>"
        funcOneMessage(mswk10518)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10519 = "TALKFONT02/font00/I<338>"
        funcOneMessage(mswk10519)
        mswk10520 = "TALKFONT02/font00/I<339>"
        funcOneMessage(mswk10520)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10521 = "TALKFONT02/font00/I<340>"
        funcOneMessage(mswk10521)
        mswk10522 = "TALKFONT02/font00/I<341>"
        funcOneMessage(mswk10522)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10523 = "TALKFONT02/font00/I<342>"
        funcOneMessage(mswk10523)
        mswk10524 = "TALKFONT02/font00/I<343>"
        funcOneMessage(mswk10524)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
