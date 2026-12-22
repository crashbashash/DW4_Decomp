-- n_dorumon_00.lua
-- First of Dorumon's two talks in the lobby: he says something different in each chapter of the story (flags 1 to 6),
-- before and after flag 20 (Leomon is free), and after flag 86 (main story cleared). Sets no flag.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11041 = "TALKFONT02/font00/I<418>"
        funcOneMessage(mswk11041)
        mswk11042 = "TALKFONT02/font00/I<419>"
        funcOneMessage(mswk11042)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11043 = "TALKFONT02/font00/I<420>"
        funcOneMessage(mswk11043)
        mswk11044 = "TALKFONT02/font00/I<421>"
        funcOneMessage(mswk11044)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11045 = "TALKFONT02/font00/I<422>"
        funcOneMessage(mswk11045)
        mswk11046 = "TALKFONT02/font00/I<423>"
        funcOneMessage(mswk11046)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11047 = "TALKFONT02/font00/I<424>"
        funcOneMessage(mswk11047)
        mswk11048 = "TALKFONT02/font00/I<425>"
        funcOneMessage(mswk11048)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11049 = "TALKFONT02/font00/I<426>"
        funcOneMessage(mswk11049)
        mswk11050 = "TALKFONT02/font00/I<427>"
        funcOneMessage(mswk11050)
        mswk11051 = "TALKFONT02/font00/I<428>"
        funcOneMessage(mswk11051)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11052 = "TALKFONT02/font00/I<429>"
        funcOneMessage(mswk11052)
        mswk11053 = "TALKFONT02/font00/I<430>"
        funcOneMessage(mswk11053)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11054 = "TALKFONT02/font00/I<431>"
        funcOneMessage(mswk11054)
        mswk11055 = "TALKFONT02/font00/I<432>"
        funcOneMessage(mswk11055)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11056 = "TALKFONT02/font00/I<433>"
        funcOneMessage(mswk11056)
        mswk11057 = "TALKFONT02/font00/I<434>"
        funcOneMessage(mswk11057)
        mswk11058 = "TALKFONT02/font00/I<435>"
        funcOneMessage(mswk11058)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
