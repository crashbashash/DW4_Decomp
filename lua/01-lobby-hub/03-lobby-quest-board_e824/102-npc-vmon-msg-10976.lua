-- n_vmon_01.lua
-- Second of Veemon's three talks in the lobby, with its own lines for each chapter of the story (flags 1 to 6),
-- before and after flag 20 (Leomon is free), and after flag 86 (main story cleared). Sets no flag.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10976 = "TALKFONT02/font00/I<537>"
        funcOneMessage(mswk10976)
        mswk10977 = "TALKFONT02/font00/I<538>"
        funcOneMessage(mswk10977)
        mswk10978 = "TALKFONT02/font00/I<539>"
        funcOneMessage(mswk10978)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10979 = "TALKFONT02/font00/I<537>"
        funcOneMessage(mswk10979)
        mswk10980 = "TALKFONT02/font00/I<540>"
        funcOneMessage(mswk10980)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10981 = "TALKFONT02/font00/I<537>"
        funcOneMessage(mswk10981)
        mswk10982 = "TALKFONT02/font00/I<541>"
        funcOneMessage(mswk10982)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10983 = "TALKFONT02/font00/I<542>"
        funcOneMessage(mswk10983)
        mswk10984 = "TALKFONT02/font00/I<543>"
        funcOneMessage(mswk10984)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10985 = "TALKFONT02/font00/I<537>"
        funcOneMessage(mswk10985)
        mswk10986 = "TALKFONT02/font00/I<544>"
        funcOneMessage(mswk10986)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10987 = "TALKFONT02/font00/I<537>"
        funcOneMessage(mswk10987)
        mswk10988 = "TALKFONT02/font00/I<545>"
        funcOneMessage(mswk10988)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10989 = "TALKFONT02/font00/I<537>"
        funcOneMessage(mswk10989)
        mswk10990 = "TALKFONT02/font00/I<546>"
        funcOneMessage(mswk10990)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_vmon", "ブイモン")
        mswk10991 = "TALKFONT02/font00/I<537>"
        funcOneMessage(mswk10991)
        mswk10992 = "TALKFONT02/font00/I<547>"
        funcOneMessage(mswk10992)
        mswk10993 = "TALKFONT02/font00/I<548>"
        funcOneMessage(mswk10993)
        funcCloseMessage("talk", "n_vmon", "ブイモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
