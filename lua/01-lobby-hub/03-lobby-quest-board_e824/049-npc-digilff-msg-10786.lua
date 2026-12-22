-- n_digilff_04.lua
-- Talk with a lobby character (n_digilff), with its own lines for each story chapter (flags 1 to 6 and 86). Sets flag
-- 0 if Death Valley is open and flag 20 (Leomon is free, Goblin Fortress is done) is still off.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10786 = "TALKFONT02/font00/I<214>"
        funcOneMessage(mswk10786)
        mswk10787 = "TALKFONT02/font00/I<215>"
        funcOneMessage(mswk10787)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10788 = "TALKFONT02/font00/I<216>"
        funcOneMessage(mswk10788)
        mswk10789 = "TALKFONT02/font00/I<217>"
        funcOneMessage(mswk10789)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10790 = "TALKFONT02/font00/I<218>"
        funcOneMessage(mswk10790)
        mswk10791 = "TALKFONT02/font00/I<219>"
        funcOneMessage(mswk10791)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10792 = "TALKFONT02/font00/I<220>"
        funcOneMessage(mswk10792)
        mswk10793 = "TALKFONT02/font00/I<221>"
        funcOneMessage(mswk10793)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10794 = "TALKFONT02/font00/I<222>"
        funcOneMessage(mswk10794)
        mswk10795 = "TALKFONT02/font00/I<223>"
        funcOneMessage(mswk10795)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10796 = "TALKFONT02/font00/I<224>"
        funcOneMessage(mswk10796)
        mswk10797 = "TALKFONT02/font00/I<225>"
        funcOneMessage(mswk10797)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10798 = "TALKFONT02/font00/I<226>"
        funcOneMessage(mswk10798)
        mswk10799 = "TALKFONT02/font00/I<227>"
        funcOneMessage(mswk10799)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10800 = "TALKFONT02/font00/I<228>"
        funcOneMessage(mswk10800)
        mswk10801 = "TALKFONT02/font00/I<229>"
        funcOneMessage(mswk10801)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
