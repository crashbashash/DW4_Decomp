-- n_digilfm_00.lua
-- Talk with the first n_digilfm of the lobby (number 0): two pages that change with the chapter flags, from the
-- lessons at the beginning to the cleared main story, and in the Death Valley chapter also with flag 20 (Leomon is
-- free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10110 = "TALKFONT02/font00/I<163>"
        funcOneMessage(mswk10110)
        mswk10111 = "TALKFONT02/font00/I<164>"
        funcOneMessage(mswk10111)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10112 = "TALKFONT02/font00/I<165>"
        funcOneMessage(mswk10112)
        mswk10113 = "TALKFONT02/font00/I<166>"
        funcOneMessage(mswk10113)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10114 = "TALKFONT02/font00/I<167>"
        funcOneMessage(mswk10114)
        mswk10115 = "TALKFONT02/font00/I<168>"
        funcOneMessage(mswk10115)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10116 = "TALKFONT02/font00/I<169>"
        funcOneMessage(mswk10116)
        mswk10117 = "TALKFONT02/font00/I<170>"
        funcOneMessage(mswk10117)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10118 = "TALKFONT02/font00/I<171>"
        funcOneMessage(mswk10118)
        mswk10119 = "TALKFONT02/font00/I<172>"
        funcOneMessage(mswk10119)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10120 = "TALKFONT02/font00/I<173>"
        funcOneMessage(mswk10120)
        mswk10121 = "TALKFONT02/font00/I<174>"
        funcOneMessage(mswk10121)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10122 = "TALKFONT02/font00/I<175>"
        funcOneMessage(mswk10122)
        mswk10123 = "TALKFONT02/font00/I<176>"
        funcOneMessage(mswk10123)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10124 = "TALKFONT02/font00/I<177>"
        funcOneMessage(mswk10124)
        mswk10125 = "TALKFONT02/font00/I<178>"
        funcOneMessage(mswk10125)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
