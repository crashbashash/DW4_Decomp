-- n_vmon_02.lua
-- One of Veemon's (n_vmon) talks in the lobby: he says something different in each story chapter (flags 1 to 6 and
-- 86, main story cleared), and in chapter 2 also depending on flag 20 (Leomon is free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10994 = "TALKFONT02/font00/I<549>"
        funcOneMessage(mswk10994)
        mswk10995 = "TALKFONT02/font00/I<550>"
        funcOneMessage(mswk10995)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10996 = "TALKFONT02/font00/I<551>"
        funcOneMessage(mswk10996)
        mswk10997 = "TALKFONT02/font00/I<552>"
        funcOneMessage(mswk10997)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10998 = "TALKFONT02/font00/I<553>"
        funcOneMessage(mswk10998)
        mswk10999 = "TALKFONT02/font00/I<554>"
        funcOneMessage(mswk10999)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk11000 = "TALKFONT02/font00/I<555>"
        funcOneMessage(mswk11000)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk11001 = "TALKFONT02/font00/I<556>"
        funcOneMessage(mswk11001)
        mswk11002 = "TALKFONT02/font00/I<557>"
        funcOneMessage(mswk11002)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk11003 = "TALKFONT02/font00/I<558>"
        funcOneMessage(mswk11003)
        mswk11004 = "TALKFONT02/font00/I<559>"
        funcOneMessage(mswk11004)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk11005 = "TALKFONT02/font00/I<560>"
        funcOneMessage(mswk11005)
        mswk11006 = "TALKFONT02/font00/I<561>"
        funcOneMessage(mswk11006)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk11007 = "TALKFONT02/font00/I<562>"
        funcOneMessage(mswk11007)
        mswk11008 = "TALKFONT02/font00/I<563>"
        funcOneMessage(mswk11008)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
