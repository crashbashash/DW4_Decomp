-- n_girumon_00.lua
-- Talk with Guilmon in the lobby. The pages follow the story: the chapter flags 1 to 6, flag 20 (Goblin Fortress is
-- done) during the Death Valley chapter, and flag 86 (main story cleared).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11330 = "TALKFONT02/font00/I<194>"
        funcOneMessage(mswk11330)
        mswk11331 = "TALKFONT02/font00/I<195>"
        funcOneMessage(mswk11331)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11332 = "TALKFONT02/font00/I<196>"
        funcOneMessage(mswk11332)
        mswk11333 = "TALKFONT02/font00/I<197>"
        funcOneMessage(mswk11333)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11334 = "TALKFONT02/font00/I<198>"
        funcOneMessage(mswk11334)
        mswk11335 = "TALKFONT02/font00/I<199>"
        funcOneMessage(mswk11335)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11336 = "TALKFONT02/font00/I<200>"
        funcOneMessage(mswk11336)
        mswk11337 = "TALKFONT02/font00/I<201>"
        funcOneMessage(mswk11337)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11338 = "TALKFONT02/font00/I<202>"
        funcOneMessage(mswk11338)
        mswk11339 = "TALKFONT02/font00/I<203>"
        funcOneMessage(mswk11339)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11340 = "TALKFONT02/font00/I<204>"
        funcOneMessage(mswk11340)
        mswk11341 = "TALKFONT02/font00/I<205>"
        funcOneMessage(mswk11341)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11342 = "TALKFONT02/font00/I<206>"
        funcOneMessage(mswk11342)
        mswk11343 = "TALKFONT02/font00/I<207>"
        funcOneMessage(mswk11343)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_girumon", "ギルモン")
        mswk11344 = "TALKFONT02/font00/I<208>"
        funcOneMessage(mswk11344)
        mswk11345 = "TALKFONT02/font00/I<209>"
        funcOneMessage(mswk11345)
        funcCloseMessage("talk", "n_girumon", "ギルモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
