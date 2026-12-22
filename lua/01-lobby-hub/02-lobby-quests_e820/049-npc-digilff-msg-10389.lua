-- n_digilff_03.lua
-- Talk with the fourth n_digilff of the lobby (number 3): two pages that change with the chapter flags, from the
-- lessons at the beginning to the cleared main story, and in the Death Valley chapter also with flag 20 (Leomon is
-- free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10389 = "TALKFONT02/font00/I<148>"
        funcOneMessage(mswk10389)
        mswk10390 = "TALKFONT02/font00/I<149>"
        funcOneMessage(mswk10390)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10391 = "TALKFONT02/font00/I<150>"
        funcOneMessage(mswk10391)
        mswk10392 = "TALKFONT02/font00/I<151>"
        funcOneMessage(mswk10392)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10393 = "TALKFONT02/font00/I<152>"
        funcOneMessage(mswk10393)
        mswk10394 = "TALKFONT02/font00/I<153>"
        funcOneMessage(mswk10394)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10395 = "TALKFONT02/font00/I<154>"
        funcOneMessage(mswk10395)
        mswk10396 = "TALKFONT02/font00/I<155>"
        funcOneMessage(mswk10396)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10397 = "TALKFONT02/font00/I<156>"
        funcOneMessage(mswk10397)
        mswk10398 = "TALKFONT02/font00/I<157>"
        funcOneMessage(mswk10398)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10399 = "TALKFONT02/font00/I<158>"
        funcOneMessage(mswk10399)
        mswk10400 = "TALKFONT02/font00/I<157>"
        funcOneMessage(mswk10400)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10401 = "TALKFONT02/font00/I<159>"
        funcOneMessage(mswk10401)
        mswk10402 = "TALKFONT02/font00/I<160>"
        funcOneMessage(mswk10402)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10403 = "TALKFONT02/font00/I<161>"
        funcOneMessage(mswk10403)
        mswk10404 = "TALKFONT02/font00/I<162>"
        funcOneMessage(mswk10404)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
