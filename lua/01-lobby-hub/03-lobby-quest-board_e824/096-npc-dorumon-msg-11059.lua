-- n_dorumon_01.lua
-- Second of Dorumon's two talks in the lobby, with its own lines for each chapter of the story (flags 1 to 6), before
-- and after flag 20 (Leomon is free), and after flag 86 (main story cleared). Sets no flag.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11059 = "TALKFONT02/font00/I<436>"
        funcOneMessage(mswk11059)
        mswk11060 = "TALKFONT02/font00/I<437>"
        funcOneMessage(mswk11060)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11061 = "TALKFONT02/font00/I<438>"
        funcOneMessage(mswk11061)
        mswk11062 = "TALKFONT02/font00/I<439>"
        funcOneMessage(mswk11062)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11063 = "TALKFONT02/font00/I<440>"
        funcOneMessage(mswk11063)
        mswk11064 = "TALKFONT02/font00/I<441>"
        funcOneMessage(mswk11064)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11065 = "TALKFONT02/font00/I<442>"
        funcOneMessage(mswk11065)
        mswk11066 = "TALKFONT02/font00/I<443>"
        funcOneMessage(mswk11066)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11067 = "TALKFONT02/font00/I<444>"
        funcOneMessage(mswk11067)
        mswk11068 = "TALKFONT02/font00/I<445>"
        funcOneMessage(mswk11068)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11069 = "TALKFONT02/font00/I<446>"
        funcOneMessage(mswk11069)
        mswk11070 = "TALKFONT02/font00/I<447>"
        funcOneMessage(mswk11070)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11071 = "TALKFONT02/font00/I<448>"
        funcOneMessage(mswk11071)
        mswk11072 = "TALKFONT02/font00/I<449>"
        funcOneMessage(mswk11072)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11073 = "TALKFONT02/font00/I<450>"
        funcOneMessage(mswk11073)
        mswk11074 = "TALKFONT02/font00/I<451>"
        funcOneMessage(mswk11074)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
