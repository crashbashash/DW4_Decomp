-- n_girumon_01.lua
-- Second of Guilmon's two talks in the lobby, with its own lines for each chapter of the story (flags 1 to 6), before
-- and after flag 20 (Leomon is free), and after flag 86 (main story cleared). Sets no flag.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11025 = "TALKFONT02/font00/I<468>"
        funcOneMessage(mswk11025)
        mswk11026 = "TALKFONT02/font00/I<469>"
        funcOneMessage(mswk11026)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11027 = "TALKFONT02/font00/I<470>"
        funcOneMessage(mswk11027)
        mswk11028 = "TALKFONT02/font00/I<471>"
        funcOneMessage(mswk11028)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11029 = "TALKFONT02/font00/I<472>"
        funcOneMessage(mswk11029)
        mswk11030 = "TALKFONT02/font00/I<473>"
        funcOneMessage(mswk11030)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11031 = "TALKFONT02/font00/I<474>"
        funcOneMessage(mswk11031)
        mswk11032 = "TALKFONT02/font00/I<475>"
        funcOneMessage(mswk11032)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11033 = "TALKFONT02/font00/I<476>"
        funcOneMessage(mswk11033)
        mswk11034 = "TALKFONT02/font00/I<477>"
        funcOneMessage(mswk11034)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11035 = "TALKFONT02/font00/I<478>"
        funcOneMessage(mswk11035)
        mswk11036 = "TALKFONT02/font00/I<479>"
        funcOneMessage(mswk11036)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11037 = "TALKFONT02/font00/I<480>"
        funcOneMessage(mswk11037)
        mswk11038 = "TALKFONT02/font00/I<481>"
        funcOneMessage(mswk11038)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11039 = "TALKFONT02/font00/I<482>"
        funcOneMessage(mswk11039)
        mswk11040 = "TALKFONT02/font00/I<483>"
        funcOneMessage(mswk11040)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
