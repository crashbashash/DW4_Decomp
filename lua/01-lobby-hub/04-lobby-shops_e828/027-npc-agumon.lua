-- n_agumon_00.lua
-- Talk with Agumon in the lobby shops, started when a player hits him. His lines follow the story chapter (flags 1 to
-- 6), change within chapter 2 once flag 20 (Leomon is free, Goblin Fortress is done) is on, and end with flag 86
-- (final boss beaten).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk11298 = "TALKFONT02/font00/I<82>"
        funcOneMessage(mswk11298)
        mswk11299 = "TALKFONT02/font00/I<83>"
        funcOneMessage(mswk11299)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk11300 = "TALKFONT02/font00/I<84>"
        funcOneMessage(mswk11300)
        mswk11301 = "TALKFONT02/font00/I<85>"
        funcOneMessage(mswk11301)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk11302 = "TALKFONT02/font00/I<86>"
        funcOneMessage(mswk11302)
        mswk11303 = "TALKFONT02/font00/I<87>"
        funcOneMessage(mswk11303)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk11304 = "TALKFONT02/font00/I<88>"
        funcOneMessage(mswk11304)
        mswk11305 = "TALKFONT02/font00/I<89>"
        funcOneMessage(mswk11305)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk11306 = "TALKFONT02/font00/I<90>"
        funcOneMessage(mswk11306)
        mswk11307 = "TALKFONT02/font00/I<91>"
        funcOneMessage(mswk11307)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk11308 = "TALKFONT02/font00/I<92>"
        funcOneMessage(mswk11308)
        mswk11309 = "TALKFONT02/font00/I<93>"
        funcOneMessage(mswk11309)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk11310 = "TALKFONT02/font00/I<94>"
        funcOneMessage(mswk11310)
        mswk11311 = "TALKFONT02/font00/I<95>"
        funcOneMessage(mswk11311)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk11312 = "TALKFONT02/font00/I<96>"
        funcOneMessage(mswk11312)
        mswk11313 = "TALKFONT02/font00/I<97>"
        funcOneMessage(mswk11313)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
