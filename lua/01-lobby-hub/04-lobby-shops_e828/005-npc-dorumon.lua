-- n_dorumon_00.lua
-- Talk with Dorumon in the lobby. The pages follow the story: the chapter flags 1 to 6, flag 20 (Goblin Fortress is
-- done) during the Death Valley chapter, and flag 86 (main story cleared).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11346 = "TALKFONT02/font00/I<179>"
        funcOneMessage(mswk11346)
        mswk11347 = "TALKFONT02/font00/I<180>"
        funcOneMessage(mswk11347)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11348 = "TALKFONT02/font00/I<181>"
        funcOneMessage(mswk11348)
        mswk11349 = "TALKFONT02/font00/I<182>"
        funcOneMessage(mswk11349)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11350 = "TALKFONT02/font00/I<183>"
        funcOneMessage(mswk11350)
        mswk11351 = "TALKFONT02/font00/I<184>"
        funcOneMessage(mswk11351)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11352 = "TALKFONT02/font00/I<185>"
        funcOneMessage(mswk11352)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11353 = "TALKFONT02/font00/I<186>"
        funcOneMessage(mswk11353)
        mswk11354 = "TALKFONT02/font00/I<187>"
        funcOneMessage(mswk11354)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11355 = "TALKFONT02/font00/I<188>"
        funcOneMessage(mswk11355)
        mswk11356 = "TALKFONT02/font00/I<189>"
        funcOneMessage(mswk11356)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11357 = "TALKFONT02/font00/I<190>"
        funcOneMessage(mswk11357)
        mswk11358 = "TALKFONT02/font00/I<191>"
        funcOneMessage(mswk11358)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_dorumon", "ドルモン")
        mswk11359 = "TALKFONT02/font00/I<192>"
        funcOneMessage(mswk11359)
        mswk11360 = "TALKFONT02/font00/I<193>"
        funcOneMessage(mswk11360)
        funcCloseMessage("talk", "n_dorumon", "ドルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
