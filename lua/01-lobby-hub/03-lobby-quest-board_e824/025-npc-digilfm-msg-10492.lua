-- n_digilfm_05.lua
-- Talk with the Digimon City resident n_digilfm, copy 5: the lines change with the story chapter (flags 1 to 6 and
-- 86) and, while Death Valley is open, with flag 20 (Leomon is free, Goblin Fortress is done). Before Leomon is free
-- it also sets flag 0.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10492 = "TALKFONT02/font00/I<311>"
        funcOneMessage(mswk10492)
        mswk10493 = "TALKFONT02/font00/I<312>"
        funcOneMessage(mswk10493)
        mswk10494 = "TALKFONT02/font00/I<313>"
        funcOneMessage(mswk10494)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10495 = "TALKFONT02/font00/I<314>"
        funcOneMessage(mswk10495)
        mswk10496 = "TALKFONT02/font00/I<315>"
        funcOneMessage(mswk10496)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10497 = "TALKFONT02/font00/I<316>"
        funcOneMessage(mswk10497)
        mswk10498 = "TALKFONT02/font00/I<317>"
        funcOneMessage(mswk10498)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10499 = "TALKFONT02/font00/I<318>"
        funcOneMessage(mswk10499)
        mswk10500 = "TALKFONT02/font00/I<319>"
        funcOneMessage(mswk10500)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10501 = "TALKFONT02/font00/I<320>"
        funcOneMessage(mswk10501)
        mswk10502 = "TALKFONT02/font00/I<321>"
        funcOneMessage(mswk10502)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10503 = "TALKFONT02/font00/I<322>"
        funcOneMessage(mswk10503)
        mswk10504 = "TALKFONT02/font00/I<323>"
        funcOneMessage(mswk10504)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10505 = "TALKFONT02/font00/I<324>"
        funcOneMessage(mswk10505)
        mswk10506 = "TALKFONT02/font00/I<325>"
        funcOneMessage(mswk10506)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10507 = "TALKFONT02/font00/I<326>"
        funcOneMessage(mswk10507)
        mswk10508 = "TALKFONT02/font00/I<327>"
        funcOneMessage(mswk10508)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
