-- n_digilff_05.lua
-- Talk with a lobby character (n_digilff), with its own lines for each story chapter (flags 1 to 6 and 86). Sets flag
-- 0 if Death Valley is open and flag 20 (Leomon is free, Goblin Fortress is done) is still off.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10802 = "TALKFONT02/font00/I<230>"
        funcOneMessage(mswk10802)
        mswk10803 = "TALKFONT02/font00/I<231>"
        funcOneMessage(mswk10803)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10804 = "TALKFONT02/font00/I<232>"
        funcOneMessage(mswk10804)
        mswk10805 = "TALKFONT02/font00/I<233>"
        funcOneMessage(mswk10805)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10806 = "TALKFONT02/font00/I<234>"
        funcOneMessage(mswk10806)
        mswk10807 = "TALKFONT02/font00/I<235>"
        funcOneMessage(mswk10807)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10808 = "TALKFONT02/font00/I<236>"
        funcOneMessage(mswk10808)
        mswk10809 = "TALKFONT02/font00/I<237>"
        funcOneMessage(mswk10809)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10810 = "TALKFONT02/font00/I<238>"
        funcOneMessage(mswk10810)
        mswk10811 = "TALKFONT02/font00/I<239>"
        funcOneMessage(mswk10811)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10812 = "TALKFONT02/font00/I<240>"
        funcOneMessage(mswk10812)
        mswk10813 = "TALKFONT02/font00/I<241>"
        funcOneMessage(mswk10813)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10814 = "TALKFONT02/font00/I<242>"
        funcOneMessage(mswk10814)
        mswk10815 = "TALKFONT02/font00/I<243>"
        funcOneMessage(mswk10815)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10816 = "TALKFONT02/font00/I<244>"
        funcOneMessage(mswk10816)
        mswk10817 = "TALKFONT02/font00/I<245>"
        funcOneMessage(mswk10817)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
