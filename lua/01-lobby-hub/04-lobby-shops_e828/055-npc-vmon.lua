-- n_vmon_00.lua
-- Talk with Veemon in the lobby shops: his lines change with the story chapter (flags 1 to 6), with flag 20 (Leomon
-- is free, Goblin Fortress is done) during the Death Valley chapter, and with flag 86 (final boss / main story
-- cleared).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk11314 = "TALKFONT02/font00/I<235>"
        funcOneMessage(mswk11314)
        mswk11315 = "TALKFONT02/font00/I<236>"
        funcOneMessage(mswk11315)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk11316 = "TALKFONT02/font00/I<237>"
        funcOneMessage(mswk11316)
        mswk11317 = "TALKFONT02/font00/I<238>"
        funcOneMessage(mswk11317)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk11318 = "TALKFONT02/font00/I<239>"
        funcOneMessage(mswk11318)
        mswk11319 = "TALKFONT02/font00/I<240>"
        funcOneMessage(mswk11319)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk11320 = "TALKFONT02/font00/I<241>"
        funcOneMessage(mswk11320)
        mswk11321 = "TALKFONT02/font00/I<242>"
        funcOneMessage(mswk11321)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk11322 = "TALKFONT02/font00/I<243>"
        funcOneMessage(mswk11322)
        mswk11323 = "TALKFONT02/font00/I<244>"
        funcOneMessage(mswk11323)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk11324 = "TALKFONT02/font00/I<245>"
        funcOneMessage(mswk11324)
        mswk11325 = "TALKFONT02/font00/I<246>"
        funcOneMessage(mswk11325)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk11326 = "TALKFONT02/font00/I<247>"
        funcOneMessage(mswk11326)
        mswk11327 = "TALKFONT02/font00/I<248>"
        funcOneMessage(mswk11327)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk11328 = "TALKFONT02/font00/I<249>"
        funcOneMessage(mswk11328)
        mswk11329 = "TALKFONT02/font00/I<250>"
        funcOneMessage(mswk11329)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
