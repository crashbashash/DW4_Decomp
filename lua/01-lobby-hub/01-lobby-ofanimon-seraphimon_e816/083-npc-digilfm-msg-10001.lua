-- n_digilfm_00.lua
-- Talk with a Digi-Elf (model n_digilfm) in the lobby: the lines change with the story chapter, from flag 1 (the
-- lessons at the beginning) through flags 2 to 6 to flag 86 (main story cleared).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10001 = "TALKFONT02/font00/I<412>"
        funcOneMessage(mswk10001)
        mswk10002 = "TALKFONT02/font00/I<413>"
        funcOneMessage(mswk10002)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10003 = "TALKFONT02/font00/I<414>"
        funcOneMessage(mswk10003)
        mswk10004 = "TALKFONT02/font00/I<415>"
        funcOneMessage(mswk10004)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10005 = "TALKFONT02/font00/I<416>"
        funcOneMessage(mswk10005)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10006 = "TALKFONT02/font00/I<417>"
        funcOneMessage(mswk10006)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10007 = "TALKFONT02/font00/I<418>"
        funcOneMessage(mswk10007)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10008 = "TALKFONT02/font00/I<419>"
        funcOneMessage(mswk10008)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10009 = "TALKFONT02/font00/I<420>"
        funcOneMessage(mswk10009)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
