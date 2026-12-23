-- n_digilff_04.lua
-- Talk with copy 4 of the female Digi-Elves (n_digilff), an admirer of Commander Ophanimon who also has a secret
-- love. Started when a player hits her; her lines follow the story chapter (flags 1 to 6 and 86). In the Death Valley
-- chapter, before Leomon is free (flag 20), it also sets flag 0, which no script of this stage asks for.

-- Flag 1: the lessons at the beginning. She talks about her admiration for Ophanimon.
if be:FLGisOn(1) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10786 = "TALKFONT02/font00/I<214>"
        funcOneMessage(mswk10786)
        mswk10787 = "TALKFONT02/font00/I<215>"
        funcOneMessage(mswk10787)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 2: Death Valley is open. Before Leomon is free (flag 20) she compares him with Ophanimon.
elseif be:FLGisOn(2) == 1 then
    if be:FLGisOn(20) == 0 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10788 = "TALKFONT02/font00/I<216>"
        funcOneMessage(mswk10788)
        mswk10789 = "TALKFONT02/font00/I<217>"
        funcOneMessage(mswk10789)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
        -- Several residents set flag 0 at this point of the story; what it stands for is not known.
        be:FLGset(0, 1)
    -- Leomon is free: she wonders where Sub-Commander Seraphimon is.
    elseif be:FLGisOn(20) == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10790 = "TALKFONT02/font00/I<218>"
        funcOneMessage(mswk10790)
        mswk10791 = "TALKFONT02/font00/I<219>"
        funcOneMessage(mswk10791)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        -- Developers' warning for a gap in the talk's conditions; it cannot be reached and shows nothing.
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 3: Death Valley's boss is beaten. She praises Ophanimon for protecting everybody.
elseif be:FLGisOn(3) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10792 = "TALKFONT02/font00/I<220>"
        funcOneMessage(mswk10792)
        mswk10793 = "TALKFONT02/font00/I<221>"
        funcOneMessage(mswk10793)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 4: Dry Land is open. From here on her lines are about her secret love.
elseif be:FLGisOn(4) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10794 = "TALKFONT02/font00/I<222>"
        funcOneMessage(mswk10794)
        mswk10795 = "TALKFONT02/font00/I<223>"
        funcOneMessage(mswk10795)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 5: Venom Jungle is open.
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10796 = "TALKFONT02/font00/I<224>"
        funcOneMessage(mswk10796)
        mswk10797 = "TALKFONT02/font00/I<225>"
        funcOneMessage(mswk10797)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 6: Machine Pit is open.
elseif be:FLGisOn(6) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10798 = "TALKFONT02/font00/I<226>"
        funcOneMessage(mswk10798)
        mswk10799 = "TALKFONT02/font00/I<227>"
        funcOneMessage(mswk10799)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Flag 86: the main story is cleared. She reveals that she loves PrinceMamemon.
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "デジルフ")
        mswk10800 = "TALKFONT02/font00/I<228>"
        funcOneMessage(mswk10800)
        mswk10801 = "TALKFONT02/font00/I<229>"
        funcOneMessage(mswk10801)
        funcCloseMessage("talk", "n_digilff", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
