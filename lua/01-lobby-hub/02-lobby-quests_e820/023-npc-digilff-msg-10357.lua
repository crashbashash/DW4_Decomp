-- n_digilff_01.lua
-- Talk of the second Digi-Elf (copy 1) in the lobby, with different lines for each story chapter: how to reach the
-- Commander Room, lost connections, the growing X Virus and at last thanks for the victory. Her first lines in the
-- Death Valley chapter also set flag 0, which no script of this stage asks for.

-- Flag 1, the lessons at the beginning: she explains the way to the Commander Room.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10357 = "TALKFONT02/font00/I<116>"
        funcOneMessage(mswk10357)
        mswk10358 = "TALKFONT02/font00/I<117>"
        funcOneMessage(mswk10358)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 2: Death Valley is open. Flag 20 tells whether Leomon is free and Goblin Fortress done.
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10359 = "TALKFONT02/font00/I<118>"
        funcOneMessage(mswk10359)
        mswk10360 = "TALKFONT02/font00/I<119>"
        funcOneMessage(mswk10360)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        -- What flag 0 stands for is not known; no script of this stage asks for it.
        be:FLGset(0, 1)
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10361 = "TALKFONT02/font00/I<120>"
        funcOneMessage(mswk10361)
        mswk10362 = "TALKFONT02/font00/I<121>"
        funcOneMessage(mswk10362)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 3: Death Valley's boss is beaten. She reports that the X Virus is spreading.
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10363 = "TALKFONT02/font00/I<122>"
        funcOneMessage(mswk10363)
        mswk10364 = "TALKFONT02/font00/I<123>"
        funcOneMessage(mswk10364)
        mswk10365 = "TALKFONT02/font00/I<124>"
        funcOneMessage(mswk10365)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 4: Dry Land is open.
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10366 = "TALKFONT02/font00/I<125>"
        funcOneMessage(mswk10366)
        mswk10367 = "TALKFONT02/font00/I<126>"
        funcOneMessage(mswk10367)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 5: Venom Jungle is open.
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10368 = "TALKFONT02/font00/I<127>"
        funcOneMessage(mswk10368)
        mswk10369 = "TALKFONT02/font00/I<128>"
        funcOneMessage(mswk10369)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 6: Machine Pit is open. She cannot find the enemy's Main Core.
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10370 = "TALKFONT02/font00/I<129>"
        funcOneMessage(mswk10370)
        mswk10371 = "TALKFONT02/font00/I<130>"
        funcOneMessage(mswk10371)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 86: the final boss is beaten. She passes on the thanks of the other servers.
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10372 = "TALKFONT02/font00/I<131>"
        funcOneMessage(mswk10372)
        mswk10373 = "TALKFONT02/font00/I<132>"
        funcOneMessage(mswk10373)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
