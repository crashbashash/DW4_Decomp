-- n_digilff_01.lua
-- Talk with another female Digi-Elf in the lobby: her lines change with the story chapter (flags 1 to 6 and 86), and
-- during Death Valley also with flag 20 (Leomon is free, Goblin Fortress is done).
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10034 = "TALKFONT02/font00/I<386>"
        funcOneMessage(mswk10034)
        mswk10035 = "TALKFONT02/font00/I<387>"
        funcOneMessage(mswk10035)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10036 = "TALKFONT02/font00/I<388>"
        funcOneMessage(mswk10036)
        mswk10037 = "TALKFONT02/font00/I<389>"
        funcOneMessage(mswk10037)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    elseif be:FLGisOn(2) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10038 = "TALKFONT02/font00/I<390>"
        funcOneMessage(mswk10038)
        mswk10039 = "TALKFONT02/font00/I<391>"
        funcOneMessage(mswk10039)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10040 = "TALKFONT02/font00/I<392>"
        funcOneMessage(mswk10040)
        mswk10041 = "TALKFONT02/font00/I<393>"
        funcOneMessage(mswk10041)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10042 = "TALKFONT02/font00/I<394>"
        funcOneMessage(mswk10042)
        mswk10043 = "TALKFONT02/font00/I<395>"
        funcOneMessage(mswk10043)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10044 = "TALKFONT02/font00/I<396>"
        funcOneMessage(mswk10044)
        mswk10045 = "TALKFONT02/font00/I<397>"
        funcOneMessage(mswk10045)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10046 = "TALKFONT02/font00/I<398>"
        funcOneMessage(mswk10046)
        mswk10047 = "TALKFONT02/font00/I<399>"
        funcOneMessage(mswk10047)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10048 = "TALKFONT02/font00/I<400>"
        funcOneMessage(mswk10048)
        mswk10049 = "TALKFONT02/font00/I<401>"
        funcOneMessage(mswk10049)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
