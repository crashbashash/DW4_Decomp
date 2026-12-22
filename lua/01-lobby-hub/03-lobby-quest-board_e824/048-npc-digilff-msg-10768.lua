-- n_digilff_03.lua
-- Talk with a lobby character (n_digilff), whose lines change with the story chapter (flags 1 to 6 and 86). Sets flag
-- 0 if Death Valley is open and flag 20 (Leomon is free, Goblin Fortress is done) is still off.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10768 = "TALKFONT02/font00/I<196>"
        funcOneMessage(mswk10768)
        mswk10769 = "TALKFONT02/font00/I<197>"
        funcOneMessage(mswk10769)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10770 = "TALKFONT02/font00/I<198>"
        funcOneMessage(mswk10770)
        mswk10771 = "TALKFONT02/font00/I<199>"
        funcOneMessage(mswk10771)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10772 = "TALKFONT02/font00/I<200>"
        funcOneMessage(mswk10772)
        mswk10773 = "TALKFONT02/font00/I<201>"
        funcOneMessage(mswk10773)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10774 = "TALKFONT02/font00/I<202>"
        funcOneMessage(mswk10774)
        mswk10775 = "TALKFONT02/font00/I<203>"
        funcOneMessage(mswk10775)
        mswk10776 = "TALKFONT02/font00/I<204>"
        funcOneMessage(mswk10776)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10777 = "TALKFONT02/font00/I<205>"
        funcOneMessage(mswk10777)
        mswk10778 = "TALKFONT02/font00/I<206>"
        funcOneMessage(mswk10778)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10779 = "TALKFONT02/font00/I<207>"
        funcOneMessage(mswk10779)
        mswk10780 = "TALKFONT02/font00/I<208>"
        funcOneMessage(mswk10780)
        mswk10781 = "TALKFONT02/font00/I<209>"
        funcOneMessage(mswk10781)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10782 = "TALKFONT02/font00/I<210>"
        funcOneMessage(mswk10782)
        mswk10783 = "TALKFONT02/font00/I<211>"
        funcOneMessage(mswk10783)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10784 = "TALKFONT02/font00/I<212>"
        funcOneMessage(mswk10784)
        mswk10785 = "TALKFONT02/font00/I<213>"
        funcOneMessage(mswk10785)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
