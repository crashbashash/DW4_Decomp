-- n_agumon_00.lua
-- Talk with Agumon in the lobby, whose lines change with the story chapter (flags 1 to 6 and 86). While Death Valley
-- is open they also depend on flag 20 (Leomon is free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10929 = "TALKFONT02/font00/I<145>"
        funcOneMessage(mswk10929)
        mswk10930 = "TALKFONT02/font00/I<146>"
        funcOneMessage(mswk10930)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10931 = "TALKFONT02/font00/I<147>"
        funcOneMessage(mswk10931)
        mswk10932 = "TALKFONT02/font00/I<148>"
        funcOneMessage(mswk10932)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10933 = "TALKFONT02/font00/I<149>"
        funcOneMessage(mswk10933)
        mswk10934 = "TALKFONT02/font00/I<150>"
        funcOneMessage(mswk10934)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10935 = "TALKFONT02/font00/I<151>"
        funcOneMessage(mswk10935)
        mswk10936 = "TALKFONT02/font00/I<152>"
        funcOneMessage(mswk10936)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10937 = "TALKFONT02/font00/I<153>"
        funcOneMessage(mswk10937)
        mswk10938 = "TALKFONT02/font00/I<154>"
        funcOneMessage(mswk10938)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10939 = "TALKFONT02/font00/I<155>"
        funcOneMessage(mswk10939)
        mswk10940 = "TALKFONT02/font00/I<156>"
        funcOneMessage(mswk10940)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10941 = "TALKFONT02/font00/I<157>"
        funcOneMessage(mswk10941)
        mswk10942 = "TALKFONT02/font00/I<158>"
        funcOneMessage(mswk10942)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10943 = "TALKFONT02/font00/I<159>"
        funcOneMessage(mswk10943)
        mswk10944 = "TALKFONT02/font00/I<160>"
        funcOneMessage(mswk10944)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
