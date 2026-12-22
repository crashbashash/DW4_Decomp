-- n_agumon_00.lua
-- Agumon's talk in the lobby: his lines depend on the current story chapter and, while Death Valley is open, on flag
-- 20 (Leomon is free, Goblin Fortress is done). It sets no flag.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10419 = "TALKFONT02/font00/I<93>"
        funcOneMessage(mswk10419)
        mswk10420 = "TALKFONT02/font00/I<94>"
        funcOneMessage(mswk10420)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10421 = "TALKFONT02/font00/I<95>"
        funcOneMessage(mswk10421)
        mswk10422 = "TALKFONT02/font00/I<96>"
        funcOneMessage(mswk10422)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10423 = "TALKFONT02/font00/I<97>"
        funcOneMessage(mswk10423)
        mswk10424 = "TALKFONT02/font00/I<98>"
        funcOneMessage(mswk10424)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10425 = "TALKFONT02/font00/I<99>"
        funcOneMessage(mswk10425)
        mswk10426 = "TALKFONT02/font00/I<100>"
        funcOneMessage(mswk10426)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10427 = "TALKFONT02/font00/I<101>"
        funcOneMessage(mswk10427)
        mswk10428 = "TALKFONT02/font00/I<102>"
        funcOneMessage(mswk10428)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10429 = "TALKFONT02/font00/I<103>"
        funcOneMessage(mswk10429)
        mswk10430 = "TALKFONT02/font00/I<104>"
        funcOneMessage(mswk10430)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10431 = "TALKFONT02/font00/I<105>"
        funcOneMessage(mswk10431)
        mswk10432 = "TALKFONT02/font00/I<106>"
        funcOneMessage(mswk10432)
        mswk10433 = "TALKFONT02/font00/I<107>"
        funcOneMessage(mswk10433)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_agumon", "アグモン")
        mswk10434 = "TALKFONT02/font00/I<108>"
        funcOneMessage(mswk10434)
        mswk10435 = "TALKFONT02/font00/I<109>"
        funcOneMessage(mswk10435)
        funcCloseMessage("talk", "n_agumon", "アグモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
