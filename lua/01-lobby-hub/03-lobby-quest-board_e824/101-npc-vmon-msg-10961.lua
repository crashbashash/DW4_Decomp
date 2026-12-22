-- n_vmon_00.lua
-- First of Veemon's three talks in the lobby: he says something different in each chapter of the story (flags 1 to
-- 6), before and after flag 20 (Leomon is free), and after flag 86 (main story cleared). Sets no flag.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10961 = "TALKFONT02/font00/I<522>"
        funcOneMessage(mswk10961)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10962 = "TALKFONT02/font00/I<523>"
        funcOneMessage(mswk10962)
        mswk10963 = "TALKFONT02/font00/I<524>"
        funcOneMessage(mswk10963)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10964 = "TALKFONT02/font00/I<525>"
        funcOneMessage(mswk10964)
        mswk10965 = "TALKFONT02/font00/I<526>"
        funcOneMessage(mswk10965)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10966 = "TALKFONT02/font00/I<527>"
        funcOneMessage(mswk10966)
        mswk10967 = "TALKFONT02/font00/I<528>"
        funcOneMessage(mswk10967)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10968 = "TALKFONT02/font00/I<529>"
        funcOneMessage(mswk10968)
        mswk10969 = "TALKFONT02/font00/I<530>"
        funcOneMessage(mswk10969)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10970 = "TALKFONT02/font00/I<531>"
        funcOneMessage(mswk10970)
        mswk10971 = "TALKFONT02/font00/I<532>"
        funcOneMessage(mswk10971)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10972 = "TALKFONT02/font00/I<533>"
        funcOneMessage(mswk10972)
        mswk10973 = "TALKFONT02/font00/I<534>"
        funcOneMessage(mswk10973)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10974 = "TALKFONT02/font00/I<535>"
        funcOneMessage(mswk10974)
        mswk10975 = "TALKFONT02/font00/I<536>"
        funcOneMessage(mswk10975)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
