-- n_girumon_00.lua
-- First of Guilmon's two talks in the lobby: he says something different in each chapter of the story (flags 1 to 6),
-- before and after flag 20 (Leomon is free), and after flag 86 (main story cleared). Sets no flag.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11009 = "TALKFONT02/font00/I<452>"
        funcOneMessage(mswk11009)
        mswk11010 = "TALKFONT02/font00/I<453>"
        funcOneMessage(mswk11010)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11011 = "TALKFONT02/font00/I<454>"
        funcOneMessage(mswk11011)
        mswk11012 = "TALKFONT02/font00/I<455>"
        funcOneMessage(mswk11012)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11013 = "TALKFONT02/font00/I<456>"
        funcOneMessage(mswk11013)
        mswk11014 = "TALKFONT02/font00/I<457>"
        funcOneMessage(mswk11014)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11015 = "TALKFONT02/font00/I<458>"
        funcOneMessage(mswk11015)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11016 = "TALKFONT02/font00/I<459>"
        funcOneMessage(mswk11016)
        mswk11017 = "TALKFONT02/font00/I<460>"
        funcOneMessage(mswk11017)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11018 = "TALKFONT02/font00/I<461>"
        funcOneMessage(mswk11018)
        mswk11019 = "TALKFONT02/font00/I<462>"
        funcOneMessage(mswk11019)
        mswk11020 = "TALKFONT02/font00/I<463>"
        funcOneMessage(mswk11020)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11021 = "TALKFONT02/font00/I<464>"
        funcOneMessage(mswk11021)
        mswk11022 = "TALKFONT02/font00/I<465>"
        funcOneMessage(mswk11022)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11023 = "TALKFONT02/font00/I<466>"
        funcOneMessage(mswk11023)
        mswk11024 = "TALKFONT02/font00/I<467>"
        funcOneMessage(mswk11024)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
