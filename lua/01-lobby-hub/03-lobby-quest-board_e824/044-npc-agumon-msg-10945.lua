-- n_agumon_01.lua
-- A second talk with Agumon in the lobby, with its own lines for each story chapter (flags 1 to 6 and 86). While
-- Death Valley is open they also depend on flag 20 (Leomon is free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10945 = "TALKFONT02/font00/I<161>"
        funcOneMessage(mswk10945)
        mswk10946 = "TALKFONT02/font00/I<162>"
        funcOneMessage(mswk10946)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10947 = "TALKFONT02/font00/I<163>"
        funcOneMessage(mswk10947)
        mswk10948 = "TALKFONT02/font00/I<164>"
        funcOneMessage(mswk10948)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10949 = "TALKFONT02/font00/I<165>"
        funcOneMessage(mswk10949)
        mswk10950 = "TALKFONT02/font00/I<166>"
        funcOneMessage(mswk10950)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10951 = "TALKFONT02/font00/I<167>"
        funcOneMessage(mswk10951)
        mswk10952 = "TALKFONT02/font00/I<168>"
        funcOneMessage(mswk10952)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10953 = "TALKFONT02/font00/I<169>"
        funcOneMessage(mswk10953)
        mswk10954 = "TALKFONT02/font00/I<170>"
        funcOneMessage(mswk10954)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10955 = "TALKFONT02/font00/I<171>"
        funcOneMessage(mswk10955)
        mswk10956 = "TALKFONT02/font00/I<172>"
        funcOneMessage(mswk10956)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10957 = "TALKFONT02/font00/I<173>"
        funcOneMessage(mswk10957)
        mswk10958 = "TALKFONT02/font00/I<174>"
        funcOneMessage(mswk10958)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10959 = "TALKFONT02/font00/I<175>"
        funcOneMessage(mswk10959)
        mswk10960 = "TALKFONT02/font00/I<176>"
        funcOneMessage(mswk10960)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
